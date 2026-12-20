using CommunityToolkit.Maui.Storage;
using CommunityToolkit.Mvvm.ComponentModel;
using CommunityToolkit.Mvvm.Input;
using Newtonsoft.Json;
using Newtonsoft.Json.Linq;
using Newtonsoft.Json.Converters;
using PoCTools;
using PoCTools.Library;
using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;


namespace Editor.ViewModel
{
    public partial class CardViewerVM : ObservableObject
    {
        public CardViewerVM(IPoCLibrary library)
        {
            Filters.PropertyChanged += Filters_PropertyChanged;
            _library = library;
        }

        IPoCLibrary _library;
        string libraryPath = string.Empty;

        private List<CardInfoVM> cards = [];

        [ObservableProperty]
        public partial CardInfoVM? SelectedCard { get; set; }
        [ObservableProperty]
        public partial FiltersVM Filters { get; set; } = new();
        [ObservableProperty]
        public partial int SelectedAttributeIndex { get; set; } = -1;
        [ObservableProperty]
        public partial int SelectedTypeIndex { get; set; } = -1;
        [ObservableProperty]
        public partial int SelectedSubTypeIndex { get; set; } = -1;
        [ObservableProperty]
        public partial int SelectedSpellTrapTypeIndex { get; set; } = -1;
        [ObservableProperty]
        public partial string SearchText { get; set; } = string.Empty;
        [ObservableProperty]
        public partial bool IsLoading { get; set; }
        [ObservableProperty]
        public partial bool IsLibraryLoaded { get; set; }
        [ObservableProperty]
        public partial bool IsFilterOpened { get; set; }
        [ObservableProperty]
        public partial bool IsCardSelected { get; set; }
        [ObservableProperty]
        public partial bool ShowFilters { get; set; }


        [ObservableProperty]
        public partial ObservableCollection<CardInfoVM> Cards { get; set; } = [];

        async Task Load(string path)
        {
            try
            {
                await _library.LoadLibrary(path);
            }
            catch (MissingBinaryException e)
            {
                await Shell.Current.DisplayAlert("Error", $"Missing binaries: {string.Join(", ", e.MissingBinaries)}", "OK");
                return;
            }
            catch (DirectoryNotFoundException e)
            {
                await Shell.Current.DisplayAlert("Error", e.Message, "OK");
                return;
            }
            catch (Exception e)
            {
                await Shell.Current.DisplayAlert("Error", $"Unexpected error occurred while loading library: {e.Message}", "OK");
                return;
            }
            libraryPath = path;
            cards.Clear();
            SelectedCard = null;
            IsCardSelected = false;
            foreach (var item in _library.Cards!)
            {
                cards.Add(new CardInfoVM(item, path));
            }
            Cards = new(cards);

            IsLibraryLoaded = true;
            //await Shell.Current.DisplayAlert("Success", "Library loaded!", "OK");
        }

        [RelayCommand]
        async Task OpenLibrary()
        {
            var result = await FolderPicker.Default.PickAsync();
            if (result.Folder != null)
            {
                IsLoading = true;
                await Load(result.Folder.Path);
                IsLoading = false;
            }

        }
        [RelayCommand]
        async Task SaveLibrary()
        {
            var result = await FolderPicker.Default.PickAsync();
            if (result.Folder != null)
            {
                bool normalize = false;
                if (_library.Cards != null && _library.Cards.Count > PoCLibrary.OriginalCardCount)
                {
                    normalize = await Shell.Current.DisplayAlert("Normalize custom cards?",
                        "Sort the custom cards by name and give them new IDs (lowest free IDs first)?\n\n" +
                        "Players with the same custom cards then get identical files, which online play needs.\n\n" +
                        "Card IDs can change: saved decks and deck files that contain custom cards may point to different cards afterwards.",
                        "Normalize", "Keep IDs");
                }

                IsLoading = true;
                try
                {
                    await _library.SaveLibrary(result.Folder.Path, normalize);
                    await Shell.Current.DisplayAlert("Success", $"Library saved!", "OK");
                }
                catch (LibraryIsNotLoadedException)
                {
                    await Shell.Current.DisplayAlert("Error", "Library is not loaded. Please load a library before saving.", "OK");
                }
                catch (Exception e)
                {
                    await Shell.Current.DisplayAlert("Error", $"Unexpected error occurred while saving library: {e.Message}", "OK");
                }
                // The custom cards may have been reordered and given new IDs: rebuild the list so it shows them
                if (normalize) RefreshCardList();
                IsLoading = false;
            }
        }
        [RelayCommand]
        async Task ImportCards()
        {
            var result = await FilePicker.Default.PickAsync(new PickOptions
            {
                PickerTitle = "Select a card file to import",
                FileTypes = new FilePickerFileType(new Dictionary<DevicePlatform, IEnumerable<string>>
                {
                    { DevicePlatform.WinUI, new[] { ".json" } },
                })
            });
            if (result == null) return;
            if (result.FullPath != null)
            {
                IsLoading = true;
                try
                {
                    var jsonString = await File.ReadAllTextAsync(result.FullPath);
                    List<CardJSON> imports = JsonConvert.DeserializeObject<List<CardJSON>>(jsonString)!;
                    List<CardJSON> failedImports = [];
                    List<(CardInfoVM existing, CardJSON import)> conflicts = [];
                    List<(int id, CardJSON import)> newImports = [];
                    List<CardJSON> autoImports = [];

                    foreach (var import in imports)
                    {
                        // No ID, or -1, means "any free ID"
                        bool autoId = string.IsNullOrWhiteSpace(import.ID) || import.ID.Trim() == "-1";
                        int? importId = autoId ? -1 : ParseImportId(import.ID);
                        if (importId == null ||
                            import.Name.Length > 64 ||
                            import.ATK < 0 || import.ATK > 5110 ||
                            import.DEF < 0 || import.DEF > 5110 ||
                            import.Level < 0 || import.Level > 12)
                        {
                            failedImports.Add(import);
                            continue;
                        }

                        // Free IDs are assigned after the cards with a fixed ID are added
                        if (autoId)
                        {
                            autoImports.Add(import);
                            continue;
                        }

                        // Search the whole library, not the filtered list
                        var existing = cards.FirstOrDefault(c => c.Card.ID == importId.Value);
                        if (existing != null) conflicts.Add((existing, import));
                        else newImports.Add((importId.Value, import));
                    }

                    // The same ID can appear more than once in the file, the last one wins
                    conflicts = conflicts.GroupBy(c => c.existing.Card.ID).Select(g => g.Last()).ToList();
                    newImports = newImports.GroupBy(n => n.id).Select(g => g.Last()).ToList();

                    bool overwrite = false;
                    if (conflicts.Count > 0)
                    {
                        string list = string.Join("\n", conflicts.Select(c => $"{c.existing.ID}   {c.existing.Name}"));
                        overwrite = await Shell.Current.DisplayAlert("Conflicts",
                            $"{conflicts.Count} card(s) already exist in the library:\n\n{list}\n\nOverwrite them?", "Yes", "No");
                    }

                    // Work out every change first, so it can be confirmed before anything is applied
                    List<(int id, CardJSON import, CardInfoVM? target, bool freeId)> plan = [];
                    var usedIds = cards.Select(c => (int)c.Card.ID).ToHashSet();

                    if (overwrite)
                    {
                        foreach (var (existing, import) in conflicts) plan.Add((existing.Card.ID, import, existing, false));
                    }
                    foreach (var (id, import) in newImports)
                    {
                        plan.Add((id, import, null, false));
                        usedIds.Add(id);
                    }
                    // Free IDs are given after the fixed ones are taken, lowest first in file order
                    foreach (var import in autoImports)
                    {
                        int freeId = Enumerable.Range(0, 4096).FirstOrDefault(i => !usedIds.Contains(i), -1);
                        if (freeId < 0)
                        {
                            failedImports.Add(import);
                            continue;
                        }
                        plan.Add((freeId, import, null, true));
                        usedIds.Add(freeId);
                    }

                    int overwritten = plan.Count(p => p.target != null);
                    int added = plan.Count(p => p.target == null && !p.freeId);
                    int autoAdded = plan.Count(p => p.freeId);
                    int skipped = overwrite ? 0 : conflicts.Count;

                    bool confirmed = false;
                    if (plan.Count > 0)
                    {
                        string list = string.Join("\n", plan.Select(p =>
                            p.target != null ? $"0x{p.id:X4}   {p.import.Name}   (overwrites {p.target.Name})" :
                            p.freeId ? $"0x{p.id:X4}   {p.import.Name}   (free ID)" :
                            $"0x{p.id:X4}   {p.import.Name}"));
                        confirmed = await Shell.Current.DisplayAlert("Confirm Import",
                            $"{plan.Count} card(s) will be imported:\n\n{list}\n\nApply these changes?", "Yes", "No");
                    }

                    if (confirmed)
                    {
                        foreach (var (id, import, target, _) in plan)
                        {
                            if (target != null)
                            {
                                ApplyImport(target, import);
                                continue;
                            }

                            Card card = new()
                            {
                                ID = (ushort)id,
                                Name = "",
                                Description = "",
                                ImageName = "token_sl.bmp",
                                PropertyBinary = 0,
                                VersionBinary = 0,
                            };
                            var newCard = new CardInfoVM(card, libraryPath);
                            ApplyImport(newCard, import);

                            _library.Cards!.Add(card);
                            cards.Add(newCard);
                            Cards.Add(newCard);
                        }

                        await Shell.Current.DisplayAlert("Import Result",
                            $"Added cards: {added}\nAdded with a free ID: {autoAdded}\nOverwritten cards: {overwritten}\nSkipped conflicts: {skipped}\nInvalid cards: {failedImports.Count}", "OK");
                    }
                    else if (plan.Count == 0)
                    {
                        await Shell.Current.DisplayAlert("Import Result",
                            $"Nothing to import.\nSkipped conflicts: {skipped}\nInvalid cards: {failedImports.Count}", "OK");
                    }
                    else
                    {
                        await Shell.Current.DisplayAlert("Import", "Import cancelled, nothing was changed.", "OK");
                    }
                }
                catch (JsonException e)
                {
                    await Shell.Current.DisplayAlert("Error", $"Failed to parse JSON: {e.Message}", "OK");
                }
                catch (LibraryIsNotLoadedException)
                {
                    await Shell.Current.DisplayAlert("Error", "Library is not loaded. Please load a library before importing cards.", "OK");
                }
                catch (Exception e)
                {
                    await Shell.Current.DisplayAlert("Error", $"Unexpected error occurred while importing cards: {e.Message}", "OK");
                }
                IsLoading = false;
            }
        }
        // The lowest card ID (0x0000 - 0x0FFF) that isn't used in the library, or null if all of them are
        int? LowestFreeId()
        {
            var used = cards.Select(c => (int)c.Card.ID).ToHashSet();
            for (int id = 0; id <= 4095; id++)
            {
                if (!used.Contains(id)) return id;
            }
            return null;
        }
        static int? ParseImportId(string value)
        {
            int id;
            if (value.StartsWith("0x", StringComparison.OrdinalIgnoreCase))
            {
                if (!int.TryParse(value[2..], NumberStyles.HexNumber, CultureInfo.InvariantCulture, out id)) return null;
            }
            else if (!int.TryParse(value, NumberStyles.Integer, CultureInfo.InvariantCulture, out id)) return null;

            return id is >= 0 and <= 4095 ? id : null;
        }
        static void ApplyImport(CardInfoVM cardInfo, CardJSON import)
        {
            cardInfo.ATK = import.ATK.ToString();
            cardInfo.DEF = import.DEF.ToString();

            cardInfo.Name = import.Name;
            cardInfo.Level = import.Level;
            cardInfo.Attribute = import.Attribute;
            cardInfo.Type = import.Type;
            cardInfo.SubType = import.SubType;
            cardInfo.SpellTrapType = import.SpellTrap;
            cardInfo.VersionYugi = import.Yugi;
            cardInfo.VersionKaiba = import.Kaiba;
            cardInfo.VersionJoey = import.Joey;
            cardInfo.ImageName = import.ImageName;
            cardInfo.Description = import.Description;
        }
        [RelayCommand]
        async Task ExportSelected()
        {
            if (SelectedCard == null) return;

            const string newFile = "Save to a new file";
            const string existingFile = "Add to an existing file";
            var choice = await Shell.Current.DisplayActionSheet("Export", "Cancel", null, newFile, existingFile);
            if (choice != newFile && choice != existingFile) return;

            // Without the ID, importing the card gives it the lowest free ID
            bool includeId = await Shell.Current.DisplayAlert("Export", "Include the card's ID?", "Yes", "No");

            // Use the values stored in the card, the ATK/DEF fields can be empty while they're being edited
            var card = SelectedCard.Card;
            CardJSON selected = new()
            {
                ID = SelectedCard.ID,
                Name = SelectedCard.Name,
                Level = SelectedCard.Level,
                Attribute = SelectedCard.Attribute,
                Type = SelectedCard.Type,
                SubType = SelectedCard.SubType,
                SpellTrap = SelectedCard.SpellTrapType,
                ATK = card.ATK,
                DEF = card.DEF,
                ImageName = SelectedCard.ImageName,
                Yugi = SelectedCard.VersionYugi,
                Kaiba = SelectedCard.VersionKaiba,
                Joey = SelectedCard.VersionJoey,
                Description = SelectedCard.Description
            };

            var selectedJson = JObject.FromObject(selected);
            if (!includeId) selectedJson.Remove(nameof(CardJSON.ID));

            IsLoading = true;
            try
            {
                if (choice == newFile)
                {
                    var json = new JArray(selectedJson).ToString(Formatting.Indented);
                    using var stream = new MemoryStream(Encoding.UTF8.GetBytes(json));
                    string fileName = string.IsNullOrWhiteSpace(selected.Name) ? $"{selected.ID}.json" : $"{selected.Name}.json";
                    foreach (char c in Path.GetInvalidFileNameChars()) fileName = fileName.Replace(c, '_');

                    var saveResult = await FileSaver.Default.SaveAsync(fileName, stream, CancellationToken.None);
                    if (saveResult.IsSuccessful)
                        await Shell.Current.DisplayAlert("Export", "Card exported successfully.", "OK");
                }
                else
                {
                    var result = await FilePicker.Default.PickAsync(new PickOptions
                    {
                        PickerTitle = "Select a card file to export to",
                        FileTypes = new FilePickerFileType(new Dictionary<DevicePlatform, IEnumerable<string>>
                        {
                            { DevicePlatform.WinUI, new[] { ".json" } },
                        })
                    });
                    if (result?.FullPath != null)
                    {
                        var jsonString = await File.ReadAllTextAsync(result.FullPath);
                        // An empty file starts a new list. The other entries are kept exactly as they are, including missing IDs
                        JArray exports = string.IsNullOrWhiteSpace(jsonString) ? [] : JArray.Parse(jsonString);

                        // Replace an earlier export of the same card instead of adding it twice. Without an ID there's nothing to match
                        int existing = -1;
                        if (includeId)
                        {
                            for (int i = 0; i < exports.Count; i++)
                            {
                                var id = exports[i][nameof(CardJSON.ID)]?.ToString();
                                if (!string.IsNullOrWhiteSpace(id) && ParseImportId(id) == card.ID) { existing = i; break; }
                            }
                        }
                        if (existing >= 0) exports[existing] = selectedJson;
                        else exports.Add(selectedJson);

                        var updatedJsonString = exports.ToString(Formatting.Indented);
                        await File.WriteAllTextAsync(result.FullPath, updatedJsonString);

                        await Shell.Current.DisplayAlert("Export", existing >= 0 ? "Card updated in the file." : "Card exported successfully.", "OK");
                    }
                }
            }
            catch (JsonException e)
            {
                await Shell.Current.DisplayAlert("Error", $"Failed to parse JSON: {e.Message}", "OK");
            }
            catch (Exception e)
            {
                await Shell.Current.DisplayAlert("Error", $"Unexpected error occurred while exporting the card: {e.Message}", "OK");
            }
            IsLoading = false;
        }
        [RelayCommand]
        async Task ToggleFilterDisplay()
        {
            ShowFilters = !ShowFilters;
        }
        [RelayCommand]
        async Task AddCard()
        {
            if (!IsLibraryLoaded)
            {
                await Shell.Current.DisplayAlert("Error", "Library is not loaded. Please load a library before adding cards.", "OK");
                return;
            }
            int? freeId = LowestFreeId();
            if (freeId == null)
            {
                await Shell.Current.DisplayAlert("Error", "There are no free IDs left (0x0000 to 0x0FFF).", "OK");
                return;
            }
            var result = await Shell.Current.DisplayPromptAsync("Add", "Card ID (hex)", "OK", "Cancel", "Hex ID, e.g. 0x1A2", initialValue: $"0x{freeId.Value:X4}");
            if (result != null)
            {
                if (result.StartsWith("0x", StringComparison.OrdinalIgnoreCase)) result = result[2..];
                if (!int.TryParse(result, NumberStyles.HexNumber, CultureInfo.InvariantCulture, out int id))
                {
                    await Shell.Current.DisplayAlert("Error", "Invalid ID. Please enter a hexadecimal ID (e.g. 0x1A2).", "OK");
                    return;
                }
                if (id < 0 || id > 4095)
                {
                    await Shell.Current.DisplayAlert("Error", "ID must be between 0 and 4095 (0x0000 to 0x0FFF).", "OK");
                    return;
                }
                if (cards.Any(c => c.Card.ID == id))
                {
                    await Shell.Current.DisplayAlert("Error", "A card with this ID already exists.", "OK");
                    return;
                }

                Card card = new()
                {
                    ID = (ushort)id,
                    Name = "",
                    Description = "",
                    ImageName = "token_sl.bmp",
                    PropertyBinary = 0,
                    VersionBinary = 0,
                    Type = CardType.Dragon,
                    Attribute = CardAttribute.Light,
                    Level = 1,
                    SpellTrapType = SpellTrapType.Normal,
                    SubType = CardSubType.Normal,
                    ATK = 0,
                    DEF = 0,
                    VersionYugi = false,
                    VersionKaiba = false,
                    VersionJoey = false
                };
                var newCard = new CardInfoVM(card, libraryPath);
                _library.Cards!.Add(card);
                cards.Add(newCard);
                Cards.Add(newCard);
                SelectedCard = Cards.Last();
            }

        }
        [RelayCommand]
        async Task RemoveCard()
        {
            if (SelectedCard == null) return;

            // Index 0 is the card back, the library and the save rely on it being first
            if (_library.Cards!.IndexOf(SelectedCard.Card) == 0)
            {
                await Shell.Current.DisplayAlert("Error", "The first entry (card back) can't be removed.", "OK");
                return;
            }

            bool confirm = await Shell.Current.DisplayAlert("Remove",
                $"Remove {SelectedCard.ID}   {SelectedCard.Name} from the library?", "Yes", "No");
            if (!confirm) return;

            var removed = SelectedCard;
            _library.Cards!.Remove(removed.Card);
            cards.Remove(removed);
            Cards.Remove(removed);

            SelectedCard = null;
            IsCardSelected = false;
        }
        // Recreates the card list from the library, like after loading
        private void RefreshCardList()
        {
            SelectedCard = null;
            IsCardSelected = false;
            cards.Clear();
            foreach (var item in _library.Cards!)
            {
                cards.Add(new CardInfoVM(item, libraryPath));
            }
            SearchText = string.Empty;
            Cards = new(cards);
        }
        partial void OnSearchTextChanged(string value)
        {
            if (string.IsNullOrWhiteSpace(SearchText))
            {
                Cards = new(cards);
            }
            else
            {
                var filteredCards = cards.Where(c => c.DisplayName.Contains(SearchText, StringComparison.OrdinalIgnoreCase)).ToList();
                Cards = new(filteredCards);
            }
        }
        private void Filters_PropertyChanged(object? sender, System.ComponentModel.PropertyChangedEventArgs e)
        {
            var filteredCards = new List<CardInfoVM>();
            foreach (var card in cards)
            {
                if (card.SubType == CardSubType.Spell)
                {
                    if (card.SpellTrapType == SpellTrapType.Normal && !Filters.NormalSpell) continue;
                    if (card.SpellTrapType == SpellTrapType.Continuous && !Filters.ContinuousSpell) continue;
                    if (card.SpellTrapType == SpellTrapType.Quickplay && !Filters.QuickPlaySpell) continue;
                    if (card.SpellTrapType == SpellTrapType.Equip && !Filters.EquipSpell) continue;
                    if (card.SpellTrapType == SpellTrapType.Ritual && !Filters.RitualSpell) continue;
                    if (card.SpellTrapType == SpellTrapType.Field && !Filters.FieldSpell) continue;
                }
                else if (card.SubType == CardSubType.Trap)
                {
                    if (card.SpellTrapType == SpellTrapType.Normal && !Filters.NormalTrap) continue;
                    if (card.SpellTrapType == SpellTrapType.Continuous && !Filters.ContinuousTrap) continue;
                    if (card.SpellTrapType == SpellTrapType.Counter && !Filters.CounterTrap) continue;
                }
                else
                {
                    if (card.SubType == CardSubType.Normal && !Filters.Normal) continue;
                    if (card.SubType == CardSubType.Effect && !Filters.Effect) continue;
                    if (card.SubType == CardSubType.Fusion && !Filters.Fusion) continue;
                    if (card.SubType == CardSubType.Ritual && !Filters.Ritual) continue;
                }

                filteredCards.Add(card);
            }

            Cards = new(filteredCards);
        }
        partial void OnSelectedCardChanged(CardInfoVM? value)
        {
            if (SelectedCard == null || value == null) return;
            IsCardSelected = true;

            SelectedAttributeIndex = AttributeList.ToList().IndexOf(value.Attribute.ToString());
            SelectedTypeIndex = TypeList.ToList().IndexOf(value.Type.ToString());
            SelectedSubTypeIndex = SubTypeList.ToList().IndexOf(value.SubType.ToString());
            SelectedSpellTrapTypeIndex = SpellTrapList.ToList().IndexOf(value.SpellTrapType.ToString());

        }
        partial void OnSelectedAttributeIndexChanged(int value)
        {
            if (Enum.TryParse<CardAttribute>(AttributeList[value], out var attr))
            {
                SelectedCard?.Attribute = attr;
            }
        }
        partial void OnSelectedTypeIndexChanged(int value)
        {
            if (Enum.TryParse<CardType>(TypeList[value], out var type))
            {
                SelectedCard?.Type = type;
            }
        }
        partial void OnSelectedSubTypeIndexChanged(int value)
        {
            if (Enum.TryParse<CardSubType>(SubTypeList[value], out var sub))
            {
                SelectedCard?.SubType = sub;
            }
        }
        partial void OnSelectedSpellTrapTypeIndexChanged(int value)
        {
            if (Enum.TryParse<SpellTrapType>(SpellTrapList[value], out var st))
            {
                SelectedCard?.SpellTrapType = st;
            }
        }
        public IReadOnlyList<string> LevelList { get; } = ["0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12"];
        public IReadOnlyList<string> AttributeList { get; } = Enum.GetNames(typeof(CardAttribute));
        public IReadOnlyList<string> TypeList { get; } = Enum.GetNames(typeof(CardType));
        public IReadOnlyList<string> SubTypeList { get; } = Enum.GetNames(typeof(CardSubType));
        public IReadOnlyList<string> SpellTrapList { get; } = Enum.GetNames(typeof(SpellTrapType));
    }
}