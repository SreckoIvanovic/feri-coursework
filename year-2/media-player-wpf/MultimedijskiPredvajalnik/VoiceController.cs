using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;
using System.Speech.Recognition;
using System.Speech.Synthesis;
using System.Windows;

namespace MultimedijskiPredvajalnik
{
    public enum VoiceState
    {
        Normal,
        ConfirmDelete
    }

    public sealed class VoiceController : IDisposable
    {
        private readonly MainWindow _ui;
        private readonly ViewModel _vm;

        private SpeechRecognitionEngine _rec;
        private readonly SpeechSynthesizer _tts = new SpeechSynthesizer();

        private Grammar _gNormal;
        private Grammar _gConfirm;

        private VoiceState _state = VoiceState.Normal;

        private bool _isRunning;

        private const float MinConfidence = 0.60f;

        public VoiceController(MainWindow ui, ViewModel vm)
        {
            _ui = ui ?? throw new ArgumentNullException(nameof(ui));
            _vm = vm ?? throw new ArgumentNullException(nameof(vm));

            _tts.SetOutputToDefaultAudioDevice();

            InitRecognizer();
            BuildGrammars();
            SwitchState(VoiceState.Normal);
        }

        private void InitRecognizer()
        {
            try
            {
                _rec = new SpeechRecognitionEngine(new CultureInfo("en-US"));
            }
            catch
            {
                _rec = new SpeechRecognitionEngine();
            }

            _rec.SetInputToDefaultAudioDevice();
            _rec.SpeechRecognized += OnSpeechRecognized;
        }

        private void BuildGrammars()
        {
            var normalChoices = new Choices(GetPhrasesForState(VoiceState.Normal).ToArray());
            _gNormal = new Grammar(new GrammarBuilder(normalChoices)) { Name = "Normal" };

            var confirmChoices = new Choices(GetPhrasesForState(VoiceState.ConfirmDelete).ToArray());
            _gConfirm = new Grammar(new GrammarBuilder(confirmChoices)) { Name = "ConfirmDelete" };

            _rec.LoadGrammar(_gNormal);
            _rec.LoadGrammar(_gConfirm);
        }

        public void Start()
        {
            if (_rec == null) return;
            if (_isRunning) return;

            try
            {
                _rec.RecognizeAsync(RecognizeMode.Multiple);
                _isRunning = true;
                Speak("Voice control is ready.");
            }
            catch (Exception ex)
            {
                _isRunning = false;
                MessageBox.Show(
                    "Cannot start speech recognition.\n\n" +
                    ex.GetType().Name + ": " + ex.Message,
                    "Voice Control");
            }
        }

        public void SwitchState(VoiceState newState)
        {
            _state = newState;

            if (_gNormal != null) _gNormal.Enabled = (_state == VoiceState.Normal);
            if (_gConfirm != null) _gConfirm.Enabled = (_state == VoiceState.ConfirmDelete);

            UpdateUiCommandsList();
        }

        private IEnumerable<string> GetPhrasesForState(VoiceState st)
        {
            if (st == VoiceState.ConfirmDelete)
            {
                return new[] { "yes", "no", "cancel" };
            }

            return new[]
            {
                "play",
                "pause",
                "stop",
                "next",
                "previous",
                "shuffle",
                "repeat",
                "edit",
                "delete",
                "help"
            };
        }

        private void UpdateUiCommandsList()
        {
            _ui.Dispatcher.Invoke(() =>
            {
                _vm.AvailableVoiceCommands.Clear();

                foreach (var line in GetUiCommandLines(_state))
                    _vm.AvailableVoiceCommands.Add(line);

                _vm.VoiceStateText = (_state == VoiceState.Normal)
                    ? "State: Normal"
                    : "State: Confirm delete";
            });
        }

        private IEnumerable<string> GetUiCommandLines(VoiceState st)
        {
            if (st == VoiceState.ConfirmDelete)
            {
                return new[]
                {
                    "yes – confirm deletion",
                    "no / cancel – cancel deletion"
                };
            }

            return new[]
            {
                "play – play or resume",
                "pause – pause playback",
                "stop – stop playback",
                "next – next item",
                "previous – previous item",
                "shuffle – toggle shuffle",
                "repeat – toggle repeat",
                "edit – open edit window",
                "delete – delete (2-step confirmation)",
                "help – hint"
            };
        }

        private void OnSpeechRecognized(object sender, SpeechRecognizedEventArgs e)
        {
            if (e?.Result == null) return;
            if (e.Result.Confidence < MinConfidence) return;

            var cmd = (e.Result.Text ?? "").Trim().ToLowerInvariant();
            _ui.Dispatcher.Invoke(() => ExecuteCommand(cmd));
        }

        private void ExecuteCommand(string cmd)
        {
            if (_state == VoiceState.ConfirmDelete)
            {
                if (cmd == "yes")
                {
                    if (_vm.SelectedItem == null)
                    {
                        Speak("Select an item first.");
                        SwitchState(VoiceState.Normal);
                        return;
                    }

                    var title = _vm.SelectedItem.Title;
                    _vm.Remove();

                    Speak($"Deleted: {title}.");
                    SwitchState(VoiceState.Normal);
                    return;
                }

                if (cmd == "no" || cmd == "cancel")
                {
                    Speak("Deletion cancelled.");
                    SwitchState(VoiceState.Normal);
                    return;
                }

                Speak("Say yes or no.");
                return;
            }

            switch (cmd)
            {
                case "play": _ui.Voice_Play(); return;
                case "pause": _ui.Voice_Pause(); return;
                case "stop": _ui.Voice_Stop(); return;
                case "next": _ui.Voice_Next(); return;
                case "previous": _ui.Voice_Prev(); return;
                case "shuffle": _ui.Voice_Shuffle(); return;
                case "repeat": _ui.Voice_Repeat(); return;
                case "edit": _ui.Voice_Edit(); return;

                case "delete":
                    if (_vm.SelectedItem == null)
                    {
                        Speak("Select an item first.");
                        return;
                    }
                    Speak("Do you want to delete the selected item? Say yes or no.");
                    SwitchState(VoiceState.ConfirmDelete);
                    return;

                case "help":
                    Speak("Commands are shown in the application.");
                    return;

                default:
                    Speak("I did not understand the command.");
                    return;
            }
        }

        public void Speak(string text)
        {
            try
            {
                _tts.SpeakAsyncCancelAll();
                _tts.SpeakAsync(text);
            }
            catch { }
        }

        public void Dispose()
        {
            try
            {
                if (_rec != null)
                {
                    try { _rec.RecognizeAsyncCancel(); } catch { }
                    try { _rec.RecognizeAsyncStop(); } catch { }

                    _rec.SpeechRecognized -= OnSpeechRecognized;
                    _rec.Dispose();
                    _rec = null;
                }
            }
            catch { }

            _tts.Dispose();
        }
    }
}