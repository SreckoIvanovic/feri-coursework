using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Text;
using System.Threading.Tasks;

namespace MultimedijskiPredvajalnik
{
    //koristio sam minimalnu pomoc sa interneta i wpf dokumentacije
    public class MediaItem : INotifyPropertyChanged
    {
        string title, filePath, imagePath, artist, genre;
        bool isPlaying;

        public string Title { get => title; set { title = value; OnPropertyChanged(); } }
        public string FilePath { get => filePath; set { filePath = value; OnPropertyChanged(); } }
        public string ImagePath { get => imagePath; set { imagePath = value; OnPropertyChanged(); } }
        public string Artist { get => artist; set { artist = value; OnPropertyChanged(); } }
        public string Genre { get => genre; set { genre = value; OnPropertyChanged(); } }
        //da li se pusta
        public bool IsPlaying { get => isPlaying; set { isPlaying = value; OnPropertyChanged(); } }

        public event PropertyChangedEventHandler PropertyChanged;

        // poziva se automatski iz svake set metode
        void OnPropertyChanged([CallerMemberName] string n = null)
            => PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(n));
    }
}