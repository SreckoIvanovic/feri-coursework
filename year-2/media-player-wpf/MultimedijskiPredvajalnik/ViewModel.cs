using System.Collections.ObjectModel;
using System.ComponentModel;
using System.Runtime.CompilerServices;
using System.Windows.Input;

namespace MultimedijskiPredvajalnik
{
    public class ViewModel : INotifyPropertyChanged
    {
        public ObservableCollection<MediaItem> Items { get; } = new();

        public ObservableCollection<string> AvailableVoiceCommands { get; } = new();

        private string _voiceStateText = "State: Normal";
        public string VoiceStateText
        {
            get => _voiceStateText;
            set { _voiceStateText = value; OnPropertyChanged(); }
        }

        private MediaItem _selectedItem;
        public MediaItem SelectedItem
        {
            get => _selectedItem;
            set
            {
                _selectedItem = value;
                OnPropertyChanged();
                SelectedItemChanged?.Invoke(this, System.EventArgs.Empty);

                if (EditStaticCmd is RelayCommand r2) r2.RaiseCanExecuteChanged();
                if (RemoveCmd is RelayCommand r3) r3.RaiseCanExecuteChanged();
            }
        }

        public ICommand AddStaticCmd { get; }
        public ICommand EditStaticCmd { get; }
        public ICommand RemoveCmd { get; }

        public void AddStatic()
        {
            Items.Add(new MediaItem
            {
                Title = "Novi demo posnetek",
                FilePath = "media/sample1.mp4",
                ImagePath = "media/thumb1.png",
                Artist = "Demo",
                Genre = "Sample"
            });
        }

        public bool CanEditStatic() => SelectedItem != null;

        public void EditStatic()
        {
            if (SelectedItem == null) return;
            SelectedItem.Title = "Spremenjen naslov (statično)";
        }

        public bool CanRemove() => SelectedItem != null;

        public void Remove()
        {
            if (SelectedItem != null) Items.Remove(SelectedItem);
        }

        public event System.EventHandler SelectedItemChanged;

        public ViewModel()
        {
            Items.Add(new MediaItem { Title = "Plaža – Relax video", FilePath = "media/sample1.mp4", ImagePath = "media/thumb1.png", Artist = "FERI Media", Genre = "Nature" });
            Items.Add(new MediaItem { Title = "Zemlja iz svemira", FilePath = "media/sample2.mp4", ImagePath = "media/thumb2.png", Artist = "ESA / NASA", Genre = "Science" });
            Items.Add(new MediaItem { Title = "Animacija – Vesolje", FilePath = "media/sample3.mp4", ImagePath = "media/thumb3.png", Artist = "Open Source", Genre = "Animation" });

            AddStaticCmd = new RelayCommand(_ => AddStatic(), _ => true);
            EditStaticCmd = new RelayCommand(_ => EditStatic(), _ => CanEditStatic());
            RemoveCmd = new RelayCommand(_ => Remove(), _ => CanRemove());
        }

        public event PropertyChangedEventHandler PropertyChanged;

        void OnPropertyChanged([CallerMemberName] string name = null)
            => PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(name));
    }
}