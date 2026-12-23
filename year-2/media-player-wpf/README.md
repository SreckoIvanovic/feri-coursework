# Multimedijski Predvajalnik WPF

WPF desktop multimedia player built with C# and .NET 8 as a university coursework project.

The app presents a local video playlist with media metadata, playback controls, add/edit item windows, and voice commands for common player actions.

## Features

- WPF desktop UI with XAML resources and reusable styles
- Local video playback with sample media assets
- Playlist items with title, artist, genre, file path, and thumbnail
- Play, pause, stop, previous, next, shuffle, and repeat controls
- Add, edit, and remove media items
- Command binding through `RelayCommand`
- `INotifyPropertyChanged` view model with observable media collection
- Voice control with `System.Speech`
- Two-step voice confirmation before deleting an item

## Tech Stack

- C#
- .NET 8
- WPF / XAML
- System.Speech

## Project Structure

```text
MultimedijskiPredvajalnik.sln
MultimedijskiPredvajalnik/
  MainWindow.xaml(.cs)     Main player window
  AddWindow.xaml(.cs)      Add media dialog
  EditWindow.xaml(.cs)     Edit media dialog
  ViewModel.cs             Playlist state and commands
  VoiceController.cs       Speech recognition and command routing
  MediaItem.cs             Media model
  Resources.xaml           Shared WPF styles
  media/                   Demo videos, thumbnails, and icons
```

## Getting Started

Requirements:

- Windows
- .NET 8 SDK
- Visual Studio 2022 or newer with desktop development workload

Build from the command line:

```bash
dotnet build
```

Run from Visual Studio by opening `MultimedijskiPredvajalnik.sln`.

## Voice Commands

Supported commands include:

- `play`
- `pause`
- `stop`
- `next`
- `previous`
- `shuffle`
- `repeat`
- `edit`
- `delete`
- `help`

Deletion uses a confirmation state where the app expects `yes`, `no`, or `cancel`.

## Notes

This project was built as a desktop multimedia-player assignment and cleaned up for portfolio presentation.
