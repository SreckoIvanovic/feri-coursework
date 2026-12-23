using System.Windows.Input;

namespace MultimedijskiPredvajalnik
{
    public static class Commands
    {
        public static readonly RoutedUICommand AddStatic =
            new RoutedUICommand("Dodaj statično", "AddStatic", typeof(Commands));

        public static readonly RoutedUICommand EditStatic =
            new RoutedUICommand("Uredi statično", "EditStatic", typeof(Commands));

        public static readonly RoutedUICommand Remove =
            new RoutedUICommand("Odstrani", "Remove", typeof(Commands));

        public static readonly RoutedUICommand OpenEditWindow =
            new RoutedUICommand("Uredi", "OpenEditWindow", typeof(Commands));

    }
}
