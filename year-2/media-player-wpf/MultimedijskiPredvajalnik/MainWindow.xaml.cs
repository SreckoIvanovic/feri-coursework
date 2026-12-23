using System;
using System.Windows;
using System.Windows.Input;

namespace MultimedijskiPredvajalnik
{
    public partial class MainWindow : Window
    {
        private ViewModel VM => this.DataContext as ViewModel;

        private EditWindow _editWindow;

        private bool _isPaused;

        private bool _isRepeat;
        private bool _isShuffle;

        private readonly Random _rng = new Random();

        private VoiceController _voice;

        public MainWindow()
        {
            InitializeComponent();

            if (VM != null)
            {
                VM.SelectedItemChanged += (_, __) => CommandManager.InvalidateRequerySuggested();
            }

            Player.MediaEnded += Player_MediaEnded;

            BtnRepeat.Opacity = 0.6;
            BtnShuffle.Opacity = 0.6;

            Loaded += MainWindow_Loaded;
            Closing += MainWindow_Closing;
        }

        private void MainWindow_Loaded(object sender, RoutedEventArgs e)
        {
            if (VM == null) return;
            _voice = new VoiceController(this, VM);
            _voice.Start();
        }

        private void MainWindow_Closing(object sender, System.ComponentModel.CancelEventArgs e)
        {
            _voice?.Dispose();
            _voice = null;
        }

        private void MenuExit_Click(object sender, RoutedEventArgs e) => Close();

        private void Menu_Add_Click(object sender, RoutedEventArgs e)
        {
            var wnd = new AddWindow { Owner = this };
            if (wnd.ShowDialog() == true && wnd.Result != null)
            {
                VM?.Items.Add(wnd.Result);
            }
        }

        private void OpenEditWindow_CanExecute(object sender, CanExecuteRoutedEventArgs e)
            => e.CanExecute = VM?.SelectedItem != null;

        private void OpenEditWindow_Executed(object sender, ExecutedRoutedEventArgs e)
        {
            if (VM?.SelectedItem == null)
            {
                MessageBox.Show("Izberi element za urejanje.", "Uredi");
                return;
            }

            if (_editWindow != null)
            {
                _editWindow.Activate();
                return;
            }

            _editWindow = new EditWindow(VM) { Owner = this };
            _editWindow.Closed += (_, __) => _editWindow = null;
            _editWindow.Show();
        }

        private void Playlist_MouseRightButtonUp(object sender, MouseButtonEventArgs e)
        {
            var title = (Playlist?.SelectedItem as MediaItem)?.Title;
            MessageBox.Show(title ?? "Ni izbrane postavke.", "Izbrani vnos");
        }

        private void Playlist_MouseDoubleClick(object sender, MouseButtonEventArgs e)
        {
            if (Playlist?.SelectedItem is MediaItem mi)
                PlayItem(mi);
        }

        private void SelectAndPlay(int nextIndex)
        {
            if (Playlist.Items.Count == 0) return;
            var index = (nextIndex + Playlist.Items.Count) % Playlist.Items.Count;
            Playlist.SelectedIndex = index;

            if (Playlist.SelectedItem is MediaItem mi)
                PlayItem(mi);
        }

        private void PlayItem(MediaItem mi)
        {
            if (VM?.Items != null)
            {
                foreach (var it in VM.Items) it.IsPlaying = false;
            }
            mi.IsPlaying = true;

            NowPlaying.Text = mi.Title;
            Player.Source = new Uri(mi.FilePath, UriKind.Relative);
            _isPaused = false;
            Player.Play();
        }

        private void BtnStop_Click(object sender, RoutedEventArgs e)
        {
            Player.Stop();
            _isPaused = false;
            NowPlaying.Text = "";

            if (VM?.Items != null)
            {
                foreach (var it in VM.Items) it.IsPlaying = false;
            }
        }

        private void BtnPlay_Click(object sender, RoutedEventArgs e)
        {
            if (Player.Source == null && Playlist.SelectedItem is MediaItem start)
            {
                PlayItem(start);
                _isPaused = false;
                return;
            }

            if (_isPaused) { Player.Play(); _isPaused = false; }
            else { Player.Pause(); _isPaused = true; }
        }

        private int GetRandomNextIndex(int currentIdx)
        {
            if (Playlist.Items.Count <= 1) return currentIdx;
            int next;
            do { next = _rng.Next(0, Playlist.Items.Count); } while (next == currentIdx);
            return next;
        }

        private void BtnPrev_Click(object sender, RoutedEventArgs e)
        {
            if (Playlist.Items.Count == 0) return;

            if (_isShuffle)
            {
                var idx = Playlist.SelectedIndex < 0 ? 0 : Playlist.SelectedIndex;
                var prevIndex = GetRandomNextIndex(idx);
                SelectAndPlay(prevIndex);
            }
            else
            {
                SelectAndPlay(Playlist.SelectedIndex - 1);
            }
            _isPaused = false;
        }

        private void BtnNext_Click(object sender, RoutedEventArgs e)
        {
            if (Playlist.Items.Count == 0) return;

            if (_isShuffle)
            {
                var idx = Playlist.SelectedIndex < 0 ? 0 : Playlist.SelectedIndex;
                var nextIndex = GetRandomNextIndex(idx);
                SelectAndPlay(nextIndex);
            }
            else
            {
                SelectAndPlay(Playlist.SelectedIndex + 1);
            }
            _isPaused = false;
        }

        private void BtnRepeat_Click(object s, RoutedEventArgs e)
        {
            _isRepeat = !_isRepeat;
            BtnRepeat.Opacity = _isRepeat ? 1.0 : 0.6;

            if (_isRepeat)
            {
                _isShuffle = false;
                BtnShuffle.Opacity = 0.6;
            }
        }

        private void BtnShuffle_Click(object s, RoutedEventArgs e)
        {
            _isShuffle = !_isShuffle;
            BtnShuffle.Opacity = _isShuffle ? 1.0 : 0.6;

            if (_isShuffle)
            {
                _isRepeat = false;
                BtnRepeat.Opacity = 0.6;
            }
        }

        private void Player_MediaEnded(object sender, RoutedEventArgs e)
        {
            if (Playlist.Items.Count == 0) return;

            var idx = Math.Max(0, Playlist.SelectedIndex);

            if (_isRepeat && Playlist.SelectedItem is MediaItem miRepeat)
            {
                _isPaused = false;
                PlayItem(miRepeat);
                return;
            }

            int nextIndex;
            if (_isShuffle) nextIndex = GetRandomNextIndex(idx);
            else nextIndex = (idx + 1) % Playlist.Items.Count;

            Playlist.SelectedIndex = nextIndex;
            if (Playlist.SelectedItem is MediaItem miNext)
            {
                _isPaused = false;
                PlayItem(miNext);
            }
        }


        public void Voice_Play()
        {
            if (Player.Source == null)
            {
                if (Playlist.SelectedItem is MediaItem start)
                {
                    PlayItem(start);
                    _voice?.Speak($"Playing: {start.Title}");
                }
                else
                {
                    _voice?.Speak("Select an item first.");
                }
                return;
            }

            if (_isPaused)
            {
                Player.Play();
                _isPaused = false;
                _voice?.Speak("Resuming.");
                return;
            }

            if (Playlist.SelectedItem is MediaItem mi)
                _voice?.Speak($"Already playing: {mi.Title}");
            else
                _voice?.Speak("Playback is active.");
        }

        public void Voice_Pause()
        {
            if (Player.Source == null)
            {
                _voice?.Speak("Nothing is playing.");
                return;
            }

            if (!_isPaused)
            {
                Player.Pause();
                _isPaused = true;
                _voice?.Speak("Paused.");
            }
            else
            {
                _voice?.Speak("Already paused.");
            }
        }

        public void Voice_Stop()
        {
            BtnStop_Click(this, new RoutedEventArgs());
            _voice?.Speak("Stopped.");
        }

        public void Voice_Next()
        {
            BtnNext_Click(this, new RoutedEventArgs());
            if (Playlist.SelectedItem is MediaItem mi) _voice?.Speak($"Next: {mi.Title}");
        }

        public void Voice_Prev()
        {
            BtnPrev_Click(this, new RoutedEventArgs());
            if (Playlist.SelectedItem is MediaItem mi) _voice?.Speak($"Previous: {mi.Title}");
        }

        public void Voice_Shuffle()
        {
            BtnShuffle_Click(this, new RoutedEventArgs());
            _voice?.Speak(_isShuffle ? "Shuffle on." : "Shuffle off.");
        }

        public void Voice_Repeat()
        {
            BtnRepeat_Click(this, new RoutedEventArgs());
            _voice?.Speak(_isRepeat ? "Repeat on." : "Repeat off.");
        }

        public void Voice_Edit()
        {
            if (VM?.SelectedItem == null)
            {
                _voice?.Speak("Select an item first.");
                return;
            }

            OpenEditWindow_Executed(this, null);
            _voice?.Speak("Opening edit window.");
        }
    }
}