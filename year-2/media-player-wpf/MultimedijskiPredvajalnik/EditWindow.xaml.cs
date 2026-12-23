using Microsoft.Win32;
using System;
using System.ComponentModel;
using System.IO;
using System.Windows;

namespace MultimedijskiPredvajalnik
{
    public partial class EditWindow : Window
    {
        private readonly ViewModel _vm;

        public EditWindow(ViewModel vm)
        {
            InitializeComponent();
            _vm = vm ?? throw new ArgumentNullException(nameof(vm));
            DataContext = _vm.SelectedItem;
            _vm.PropertyChanged += VmOnPropertyChanged;
        }

        private void VmOnPropertyChanged(object sender, PropertyChangedEventArgs e)
        {
            if (e.PropertyName == nameof(ViewModel.SelectedItem))
            {
                Dispatcher.Invoke(() =>
                {
                    this.DataContext = _vm.SelectedItem;
                });
            }
        }

        private void ReplaceVideo_Click(object sender, RoutedEventArgs e)
        {
            if (DataContext is not MediaItem mi) return;

            var dlg = new OpenFileDialog
            {
                Filter = "MP4 video (*.mp4)|*.mp4|Vse datoteke (*.*)|*.*",
                Multiselect = false
            };
            if (dlg.ShowDialog(this) == true)
            {
                mi.FilePath = MakeRelative(dlg.FileName); // odmah se vidi
            }
        }

        private void ReplaceImage_Click(object sender, RoutedEventArgs e)
        {
            if (DataContext is not MediaItem mi) return;

            var dlg = new OpenFileDialog
            {
                Filter = "JPEG slika (*.jpeg;*.jpg)|*.jpeg;*.jpg|Vse slike|*.png;*.bmp;*.gif;*.jpeg;*.jpg",
                Multiselect = false
            };
            if (dlg.ShowDialog(this) == true)
            {
                var rel = MakeRelative(dlg.FileName);
                mi.ImagePath = rel;
            }
        }

        private void ImgPreview_MouseLeftButtonUp(object sender, System.Windows.Input.MouseButtonEventArgs e)
        {
            ReplaceImage_Click(sender, new RoutedEventArgs());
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

        private void Close_Click(object sender, RoutedEventArgs e) => this.Close();

        protected override void OnClosed(EventArgs e)
        {
            base.OnClosed(e);
            if (_vm != null) _vm.PropertyChanged -= VmOnPropertyChanged;
        }
    }
}
