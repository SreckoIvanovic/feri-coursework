using Microsoft.Win32;
using System.IO;
using System.Windows;

namespace MultimedijskiPredvajalnik
{
    public partial class AddWindow : Window
    {
        public MediaItem Result { get; private set; }

        public AddWindow()
        {
            InitializeComponent();
        }

        private void PickVideo_Click(object sender, RoutedEventArgs e)
        {
            var dlg = new OpenFileDialog
            {
                Filter = "MP4 video (*.mp4)|*.mp4|Vse datoteke (*.*)|*.*",
                Multiselect = false
            };
            if (dlg.ShowDialog(this) == true)
            {
                TbFile.Text = MakeRelative(dlg.FileName);
            }
        }

        private void PickImage_Click(object sender, RoutedEventArgs e)
        {
            var dlg = new OpenFileDialog
            {
                Filter = "JPEG slika (*.jpeg;*.jpg)|*.jpeg;*.jpg|Vse slike|*.png;*.bmp;*.gif;*.jpeg;*.jpg",
                Multiselect = false
            };
            if (dlg.ShowDialog(this) == true)
            {
                var rel = MakeRelative(dlg.FileName);
                ImgPreview.Source = new System.Windows.Media.Imaging.BitmapImage(new System.Uri(rel, System.UriKind.RelativeOrAbsolute));
                ImgPreview.Tag = rel;
            }
        }

        private void ImgPreview_MouseLeftButtonUp(object sender, System.Windows.Input.MouseButtonEventArgs e)
        {
            PickImage_Click(sender, new RoutedEventArgs());
        }

        private string MakeRelative(string absolutePath)
        {
            try
            {
                var baseDir = System.IO.Path.GetFullPath(System.AppContext.BaseDirectory);
                var rel = Path.GetRelativePath(baseDir, absolutePath);
                return rel.Replace('\\', '/');
            }
            catch { return absolutePath; }
        }

        private void Cancel_Click(object sender, RoutedEventArgs e) => DialogResult = false;

        private void Ok_Click(object sender, RoutedEventArgs e)
        {
            if (string.IsNullOrWhiteSpace(TbTitle.Text))
            {
                MessageBox.Show("Vnesi naslov.", "Dodaj");
                return;
            }
            if (string.IsNullOrWhiteSpace(TbFile.Text) || !TbFile.Text.EndsWith(".mp4"))
            {
                MessageBox.Show("Izberi .mp4 datoteko.", "Dodaj");
                return;
            }

            Result = new MediaItem
            {
                Title = TbTitle.Text.Trim(),
                Artist = TbArtist.Text.Trim(),
                Genre = TbGenre.Text.Trim(),
                FilePath = TbFile.Text.Trim(),
                ImagePath = (ImgPreview.Tag as string) ?? "media/thumb1.png"
            };
            DialogResult = true;
        }
    }
}
