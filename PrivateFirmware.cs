using System;
using System.ComponentModel;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Text;
using System.Windows.Forms;

public static class PrivateFirmware
{
    // Must match the public ST_MACRO_5 text array in keymap.c.
    const int SlotSize = 129;
    const string Title = "Moonlander private firmware";

    static uint DfuCrc(byte[] image)
    {
        uint crc = 0xffffffff;
        for (int i = 0; i < image.Length - 4; i++)
        {
            crc ^= image[i];
            for (int bit = 0; bit < 8; bit++)
                crc = (crc >> 1) ^ ((crc & 1) == 0 ? 0u : 0xedb88320u);
        }
        return crc;
    }

    static int FindSlot(byte[] image)
    {
        int end = image.Length;
        if (end < SlotSize + 16 || BitConverter.ToUInt16(image, end - 14) != 0xdf11 ||
            BitConverter.ToUInt16(image, end - 12) != 0x0483 ||
            Encoding.ASCII.GetString(image, end - 8, 4) != "UFD\x10" ||
            BitConverter.ToUInt32(image, end - 4) != DfuCrc(image))
            throw new InvalidDataException("Invalid Moonlander DFU image or checksum.");

        string slot = "TEMP\0MOONLANDER_MACRO_V1".PadRight(SlotSize, '\0');
        string body = Encoding.ASCII.GetString(image, 0, end - 16);
        int offset = body.IndexOf(slot, StringComparison.Ordinal);
        if (offset < 0 || offset != body.LastIndexOf(slot, StringComparison.Ordinal))
            throw new InvalidDataException("Expected exactly one public TEMP slot.");
        return offset;
    }

    static string BuildTemplate()
    {
        var start = new ProcessStartInfo {
            FileName = @"C:\QMK_MSYS\usr\bin\bash.exe",
            Arguments = "-lc \"cd ~/qmk_firmware && repo=$(cygpath -au \\\"$KEYMAP_ROOT\\\") && " +
                        "make -j4 zsa/moonlander:main MAIN_KEYMAP_PATH_1=\\\"$repo\\\"\"",
            UseShellExecute = false
        };
        using (var process = Process.Start(start))
        {
            process.WaitForExit();
            if (process.ExitCode != 0)
                throw new InvalidOperationException("QMK build failed. Check the console for details.");
        }
        return Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.UserProfile),
                            @"qmk_firmware\.build\zsa_moonlander_main.bin");
    }

    static void ValidatePassword(string password, string confirmation)
    {
        if (password != confirmation)
            throw new ArgumentException("Passwords do not match.");
        if (password.Length == 0 || password.Length >= SlotSize)
            throw new ArgumentException("Enter 1 to 128 characters.");
        foreach (char ch in password)
            if (ch < ' ' || ch > '~')
                throw new ArgumentException("Use printable US ASCII characters only.");
    }

    static void Save(string source, string password, string folder)
    {
        string target = Path.Combine(folder, "moonlander-private.bin");
        if (String.Equals(Path.GetFullPath(source), target, StringComparison.OrdinalIgnoreCase))
            throw new IOException("The private output file cannot be used as a template.");
        byte[] image = File.ReadAllBytes(source);
        int offset = FindSlot(image);

        // Reject redirected paths and Git worktrees before creating any private file.
        for (var dir = new DirectoryInfo(folder); dir != null; dir = dir.Parent)
        {
            string git = Path.Combine(dir.FullName, ".git");
            if (File.Exists(git) || Directory.Exists(git) ||
                (dir.Exists && (dir.Attributes & FileAttributes.ReparsePoint) != 0))
                throw new IOException("Private output must be outside Git and redirected folders.");
        }
        Directory.CreateDirectory(folder);
        string temp = Path.Combine(folder, Guid.NewGuid().ToString("N") + ".bin");
        try
        {
            Array.Clear(image, offset, SlotSize);
            Encoding.ASCII.GetBytes(password, 0, password.Length, image, offset);
            BitConverter.GetBytes(DfuCrc(image)).CopyTo(image, image.Length - 4);
            using (var stream = new FileStream(temp, FileMode.CreateNew, FileAccess.Write))
                stream.Write(image, 0, image.Length);
            if (File.Exists(target)) File.Replace(temp, target, null);
            else File.Move(temp, target);
        }
        finally
        {
            Array.Clear(image, offset, SlotSize);
            File.Delete(temp);
        }
    }

    public static void Run()
    {
        string folder = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),
                                     @"Moonlander\Private");

        Application.EnableVisualStyles();
        using (var form = new Form {
            Text = Title, StartPosition = FormStartPosition.CenterScreen,
            FormBorderStyle = FormBorderStyle.FixedDialog, MaximizeBox = false,
            MinimizeBox = false, AutoSize = true, AutoSizeMode = AutoSizeMode.GrowAndShrink,
            Padding = new Padding(14), Font = SystemFonts.MessageBoxFont })
        {
            var panel = new FlowLayoutPanel { AutoSize = true, FlowDirection = FlowDirection.TopDown,
                WrapContents = false, Dock = DockStyle.Fill };
            var first = new TextBox { UseSystemPasswordChar = true, Width = 390 };
            var confirm = new TextBox { UseSystemPasswordChar = true, Width = 390 };
            var existing = new Button { Text = "Use existing .bin...", AutoSize = true };
            var build = new Button { Text = "Build new firmware", AutoSize = true };
            var cancel = new Button { Text = "Cancel", DialogResult = DialogResult.Cancel };
            var buttons = new FlowLayoutPanel { AutoSize = true, WrapContents = false };
            buttons.Controls.AddRange(new Control[] { existing, build, cancel });
            panel.Controls.AddRange(new Control[] {
                new Label { AutoSize = true, Text =
                    "The password can be recovered from the file and keyboard.\n" +
                    "Saving replaces your previous private build.\n" },
                new Label { AutoSize = true, Text = "Password (1-128 printable US ASCII characters)" },
                first, new Label { AutoSize = true, Text = "Confirm password" }, confirm, buttons
            });
            form.Controls.Add(panel);
            form.AcceptButton = build;
            form.CancelButton = cancel;
            Action<Exception> warn = error =>
                MessageBox.Show(form, error.Message, Title, MessageBoxButtons.OK, MessageBoxIcon.Warning);
            Action<string> save = source => {
                try
                {
                    Save(source, first.Text, folder);
                    form.DialogResult = DialogResult.OK;
                }
                catch (Exception error) { warn(error); }
            };
            var worker = new BackgroundWorker();
            worker.DoWork += (sender, args) => args.Result = BuildTemplate();
            worker.RunWorkerCompleted += (sender, args) => {
                panel.Enabled = true;
                build.Text = "Build new firmware";
                if (args.Error != null) warn(args.Error);
                else save((string)args.Result);
            };
            form.FormClosing += (sender, args) => args.Cancel = worker.IsBusy;
            EventHandler start = (sender, args) => {
                try { ValidatePassword(first.Text, confirm.Text); }
                catch (ArgumentException error) { warn(error); return; }
                if (sender == existing)
                {
                    using (var picker = new OpenFileDialog {
                        Title = "Select a public Moonlander TEMP template",
                        InitialDirectory = Environment.GetEnvironmentVariable("KEYMAP_ROOT"),
                        Filter = "Firmware binaries (*.bin)|*.bin", RestoreDirectory = true })
                    {
                        if (picker.ShowDialog(form) == DialogResult.OK) save(picker.FileName);
                    }
                    return;
                }
                panel.Enabled = false;
                build.Text = "Building...";
                worker.RunWorkerAsync();
            };
            existing.Click += start;
            build.Click += start;
            if (form.ShowDialog() == DialogResult.OK)
                Process.Start("explorer.exe", "\"" + folder + "\"");
        }
    }
}
