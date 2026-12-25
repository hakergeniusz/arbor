//! Minimal built-in translations. English is the source language and the
//! fallback for any key missing from the selected language.
//!
//! The key of every entry is the English source string itself, so the
//! fallback path costs nothing. Use `tr()` for static strings and `trf!()`
//! for templates with `{}` placeholders (argument order must match the
//! English source, and every translation must keep the same number and
//! order of `{}` markers).
//!
//! Language selection: `$<APP>_LANG` > `LANGUAGE` > `LC_ALL` > `LC_MESSAGES`
//! > `LANG`. Unrecognized values fall back to English.

const ENV_VAR: &str = "ARBOR_LANG";

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Lang {
    English,
    Polish,
    German,
    French,
    Spanish,
}

impl Lang {
    fn from_code(code: &str) -> Option<Lang> {
        match code.to_ascii_lowercase().get(..2)? {
            "en" => Some(Lang::English),
            "pl" => Some(Lang::Polish),
            "de" => Some(Lang::German),
            "fr" => Some(Lang::French),
            "es" => Some(Lang::Spanish),
            _ => None,
        }
    }
}

static LANG: std::sync::OnceLock<Lang> = std::sync::OnceLock::new();

/// Force a language (tests only). First call wins; later calls are ignored.
#[doc(hidden)]
#[cfg(test)]
pub fn set_for_tests(lang: Lang) {
    let _ = LANG.set(lang);
}

/// Parse one locale value (e.g. "pl_PL.UTF-8@euro") into a language.
/// "C" and "POSIX" are not languages — they map to no language.
fn from_locale(v: &str) -> Option<Lang> {
    let v = v.trim();
    if v.is_empty() || v == "C" || v == "POSIX" {
        return None;
    }
    Lang::from_code(v.split(['.', '@']).next().unwrap_or("").trim())
}

/// Locale resolution, gettext-style:
/// `$ARBOR_LANG` (explicit override) → `LANGUAGE` → `LC_ALL` → `LC_MESSAGES` → `LANG`.
/// A locale of "C"/"POSIX" disables translations entirely (English), matching
/// gettext: LANGUAGE is ignored when the locale is C.
fn detect() -> Lang {
    if let Ok(v) = std::env::var(ENV_VAR) {
        return from_locale(&v).unwrap_or(Lang::English);
    }
    let effective = ["LC_ALL", "LC_MESSAGES", "LANG"]
        .iter()
        .filter_map(|k| std::env::var(k).ok())
        .map(|v| v.trim().to_string())
        .find(|v| !v.is_empty());
    let is_c = effective.as_deref().is_none_or(|e| e == "C" || e == "POSIX");
    if !is_c {
        if let Ok(v) = std::env::var("LANGUAGE") {
            for part in v.split(':') {
                if let Some(lang) = from_locale(part) {
                    return lang;
                }
            }
        }
    }
    effective.and_then(|e| from_locale(&e)).unwrap_or(Lang::English)
}

/// The language the UI uses (detected once on first use).
pub fn current() -> Lang {
    *LANG.get_or_init(detect)
}

/// Translate a static UI string. Unknown keys pass through unchanged.
pub fn tr(key: &'static str) -> &'static str {
    let table: fn(&'static str) -> Option<&'static str> = match current() {
        Lang::English => |_| None,
        Lang::Polish => pl,
        Lang::German => de,
        Lang::French => fr,
        Lang::Spanish => es,
    };
    table(key).unwrap_or(key)
}

/// Substitute `{}` placeholders in a translated template, in order of
/// appearance. Used by [`trf!`].
#[doc(hidden)]
#[inline]
pub fn fill(template: &str, args: &[String]) -> String {
    let mut out = String::with_capacity(template.len() + 16);
    let mut rest = template;
    let mut args = args.iter();
    while let Some(i) = rest.find("{}") {
        out.push_str(&rest[..i]);
        match args.next() {
            Some(a) => out.push_str(a),
            None => out.push_str("{}"),
        }
        rest = &rest[i + 2..];
    }
    out.push_str(rest);
    out
}

#[doc(hidden)]
#[inline]
pub fn __to_string<T: std::fmt::Display>(v: &T) -> String {
    v.to_string()
}

/// Translate a template string and substitute `{}` placeholders in order.
#[macro_export]
macro_rules! trf {
    ($key:literal $(, $arg:expr)* $(,)?) => {{
        let t = $crate::i18n::tr($key);
        $crate::i18n::fill(t, &[$($crate::i18n::__to_string(&$arg)),*])
    }};
}

fn pl(key: &'static str) -> Option<&'static str> {
    Some(match key {
        "Scan Folder…" => "Skanuj folder…",
        "Clear Recent List" => "Wyczyść listę ostatnich",
        "Preferences" => "Preferencje",
        "Keyboard Shortcuts" => "Skróty klawiaturowe",
        "Help" => "Pomoc",
        "About Arbor" => "O programie Arbor",
        "Failed to open help" => "Nie udało się otworzyć pomocy",
        "Home Folder" => "Folder domowy",
        "This Device" => "Ten komputer",
        "{} Available" => "{} dostępne",
        "{} Total" => "{} łącznie",
        "Back" => "Wstecz",
        "Refresh" => "Odśwież",
        "Main Menu" => "Menu główne",
        "Devices & Locations" => "Urządzenia i lokalizacje",
        "Loading cached scan…" => "Wczytywanie zapisanego skanu…",
        "Scanning…" => "Skanowanie…",
        "Refreshing…" => "Odświeżanie…",
        "Restored scan from cache ({})" => "Przywrócono skan z pamięci podręcznej ({})",
        "{} · {} scanned" => "{} · przeskanowano {}",
        "“{}” is not a valid folder" => "„{}” nie jest prawidłowym folderem",
        "Could not refresh “{}” — showing cached data" => "Nie udało się odświeżyć „{}” — pokazywanie danych z pamięci podręcznej",
        "Failed to open file" => "Nie udało się otworzyć pliku",
        "Copied to clipboard" => "Skopiowano do schowka",
        "Failed to move folder to Trash" => "Nie udało się przenieść folderu do Kosza",
        "Failed to move file to Trash" => "Nie udało się przenieść pliku do Kosza",
        "Restored from Trash" => "Przywrócono z Kosza",
        "Failed to restore from Trash: {}" => "Nie udało się przywrócić z Kosza: {}",
        "Moved to Trash" => "Przeniesiono do Kosza",
        "Undo" => "Cofnij",
        "Open Externally" => "Otwórz zewnętrznie",
        "Copy Path to Clipboard" => "Kopiuj ścieżkę do schowka",
        "Move to Trash" => "Przenieś do Kosza",
        "unknown time" => "nieznany czas",
        "1 item" => "1 element",
        "{} items" => "{} elementów",
        "Unknown" => "Nieznane",
        "Today" => "Dziś",
        "1 day" => "1 dzień",
        "{} days" => "{} dni",
        "<b>Files may take more space than shown</b>" => "<b>Pliki mogą zajmować więcej miejsca, niż pokazano</b>",
        "Folder" => "Folder",
        "Size" => "Rozmiar",
        "Contents" => "Zawartość",
        "Modified" => "Zmodyfikowano",
        "Rings Chart" => "Wykres pierścieniowy",
        "Treemap Chart" => "Mapa drzewiasta",
        "expanded, " => "rozwinięty, ",
        "collapsed, " => "zwinięty, ",
        "Move folder to Trash?" => "Przenieść folder do Kosza?",
        "Move file to Trash?" => "Przenieść plik do Kosza?",
        "Folder:" => "Folder:",
        "File:" => "Plik:",
        "Path:" => "Ścieżka:",
        "The folder and all of its contents will be moved to the Trash. You can restore it from the Trash later." => "Folder i cała jego zawartość zostaną przeniesione do Kosza. Możesz go później przywrócić z Kosza.",
        "The file will be moved to the Trash. You can restore it from the Trash later." => "Plik zostanie przeniesiony do Kosza. Możesz go później przywrócić z Kosza.",
        "Cancel" => "Anuluj",
        "Open" => "Otwórz",
        "Recursively analyze mount points" => "Rekurencyjnie analizuj punkty montowania",
        "Select Folder" => "Wybierz folder",
        "Select Location to Ignore" => "Wybierz lokalizację do ignorowania",
        "Chart" => "Wykres",
        "Show chart" => "Pokaż wykres",
        "Display the rings and treemap pane beside the item list" => "Pokazuj panel pierścieni i drzewa po prawej stronie listy elementów",
        "Scanning" => "Skanowanie",
        "Cache scan results" => "Zapisuj wyniki skanowania w pamięci podręcznej",
        "Re-open recent folders instantly; Refresh re-scans without using the cache" => "Otwieraj ostatnie foldery natychmiast; Odśwież skanuje ponownie bez użycia pamięci podręcznej",
        "Locations to Ignore" => "Ignorowane lokalizacje",
        "Ignored locations are excluded from scans." => "Ignorowane lokalizacje są pomijane podczas skanowania.",
        "+ Add Location" => "+ Dodaj lokalizację",
        "Remove" => "Usuń",
        "Implementation" => "Implementacja",
        "Team B — independent clean-room implementation" => "Team B — niezależna implementacja clean-room",
        "General" => "Ogólne",
        "Show Help" => "Pokaż pomoc",
        "Open Main Menu" => "Otwórz menu główne",
        "Quit" => "Zakończ",
        "Show Keyboard Shortcuts" => "Pokaż skróty klawiaturowe",
        "Show Preferences" => "Pokaż preferencje",
        "Scan Folder" => "Skanuj folder",
        "Refresh Current Location" => "Odśwież bieżącą lokalizację",
                "Rings chart" => "Wykres pierścieniowy",
        "Rings chart, {}" => "Wykres pierścieniowy, {}",
        "Rings chart, total {}; top items: {}" => "Wykres pierścieniowy, łącznie {}; główne elementy: {}",
        "Treemap chart" => "Mapa drzewiasta",
        "Treemap of {}, total {}" => "Mapa drzewiasta: {}, łącznie {}",
        "{}: {} ({})" => "{}: {} ({})",
_ => return None,
    })
}

fn de(key: &'static str) -> Option<&'static str> {
    Some(match key {
        "Scan Folder…" => "Ordner scannen…",
        "Clear Recent List" => "Zuletzt-verwendete-Liste leeren",
        "Preferences" => "Einstellungen",
        "Keyboard Shortcuts" => "Tastaturkürzel",
        "Help" => "Hilfe",
        "About Arbor" => "Über Arbor",
        "Failed to open help" => "Hilfe konnte nicht geöffnet werden",
        "Home Folder" => "Persönlicher Ordner",
        "This Device" => "Dieses Gerät",
        "{} Available" => "{} verfügbar",
        "{} Total" => "{} insgesamt",
        "Back" => "Zurück",
        "Refresh" => "Aktualisieren",
        "Main Menu" => "Hauptmenü",
        "Devices & Locations" => "Geräte & Orte",
        "Loading cached scan…" => "Zwischengespeicherter Scan wird geladen…",
        "Scanning…" => "Scannen…",
        "Refreshing…" => "Aktualisieren…",
        "Restored scan from cache ({})" => "Scan aus dem Cache wiederhergestellt ({})",
        "{} · {} scanned" => "{} · {} gescannt",
        "“{}” is not a valid folder" => "„{}“ ist kein gültiger Ordner",
        "Could not refresh “{}” — showing cached data" => "„{}“ konnte nicht aktualisiert werden — zwischengespeicherte Daten werden angezeigt",
        "Failed to open file" => "Datei konnte nicht geöffnet werden",
        "Copied to clipboard" => "In die Zwischenablage kopiert",
        "Failed to move folder to Trash" => "Ordner konnte nicht in den Papierkorb verschoben werden",
        "Failed to move file to Trash" => "Datei konnte nicht in den Papierkorb verschoben werden",
        "Restored from Trash" => "Aus dem Papierkorb wiederhergestellt",
        "Failed to restore from Trash: {}" => "Wiederherstellen aus dem Papierkorb fehlgeschlagen: {}",
        "Moved to Trash" => "In den Papierkorb verschoben",
        "Undo" => "Rückgängig",
        "Open Externally" => "Extern öffnen",
        "Copy Path to Clipboard" => "Pfad in Zwischenablage kopieren",
        "Move to Trash" => "In den Papierkorb verschieben",
        "unknown time" => "unbekannter Zeitpunkt",
        "1 item" => "1 Element",
        "{} items" => "{} Elemente",
        "Unknown" => "Unbekannt",
        "Today" => "Heute",
        "1 day" => "1 Tag",
        "{} days" => "{} Tage",
        "<b>Files may take more space than shown</b>" => "<b>Dateien belegen möglicherweise mehr Speicherplatz als angezeigt</b>",
        "Folder" => "Ordner",
        "Size" => "Größe",
        "Contents" => "Inhalt",
        "Modified" => "Geändert",
        "Rings Chart" => "Ringdiagramm",
        "Treemap Chart" => "Flächendiagramm",
        "expanded, " => "erweitert, ",
        "collapsed, " => "eingeklappt, ",
        "Move folder to Trash?" => "Ordner in den Papierkorb verschieben?",
        "Move file to Trash?" => "Datei in den Papierkorb verschieben?",
        "Folder:" => "Ordner:",
        "File:" => "Datei:",
        "Path:" => "Pfad:",
        "The folder and all of its contents will be moved to the Trash. You can restore it from the Trash later." => "Der Ordner und sein gesamter Inhalt werden in den Papierkorb verschoben. Sie können ihn später aus dem Papierkorb wiederherstellen.",
        "The file will be moved to the Trash. You can restore it from the Trash later." => "Die Datei wird in den Papierkorb verschoben. Sie können sie später aus dem Papierkorb wiederherstellen.",
        "Cancel" => "Abbrechen",
        "Open" => "Öffnen",
        "Recursively analyze mount points" => "Einhängepunkte rekursiv analysieren",
        "Select Folder" => "Ordner auswählen",
        "Select Location to Ignore" => "Auszublendenden Ort auswählen",
        "Chart" => "Diagramm",
        "Show chart" => "Diagramm anzeigen",
        "Display the rings and treemap pane beside the item list" => "Ring- und Flächendiagramm neben der Elementliste anzeigen",
        "Scanning" => "Scannen",
        "Cache scan results" => "Scanergebnisse zwischenspeichern",
        "Re-open recent folders instantly; Refresh re-scans without using the cache" => "Zuletzt verwendete Ordner sofort öffnen; „Aktualisieren“ scannt neu, ohne den Cache zu verwenden",
        "Locations to Ignore" => "Ignorierte Orte",
        "Ignored locations are excluded from scans." => "Ignorierte Orte werden beim Scannen ausgeschlossen.",
        "+ Add Location" => "+ Ort hinzufügen",
        "Remove" => "Entfernen",
        "Implementation" => "Implementierung",
        "Team B — independent clean-room implementation" => "Team B — unabhängige Clean-Room-Implementierung",
        "General" => "Allgemein",
        "Show Help" => "Hilfe anzeigen",
        "Open Main Menu" => "Hauptmenü öffnen",
        "Quit" => "Beenden",
        "Show Keyboard Shortcuts" => "Tastaturkürzel anzeigen",
        "Show Preferences" => "Einstellungen anzeigen",
        "Scan Folder" => "Ordner scannen",
        "Refresh Current Location" => "Aktuellen Ort aktualisieren",
                "Rings chart" => "Ringdiagramm",
        "Rings chart, {}" => "Ringdiagramm, {}",
        "Rings chart, total {}; top items: {}" => "Ringdiagramm, gesamt {}; Hauptelemente: {}",
        "Treemap chart" => "Flächendiagramm",
        "Treemap of {}, total {}" => "Flächendiagramm von {}, gesamt {}",
        "{}: {} ({})" => "{}: {} ({})",
_ => return None,
    })
}

fn fr(key: &'static str) -> Option<&'static str> {
    Some(match key {
        "Scan Folder…" => "Analyser un dossier…",
        "Clear Recent List" => "Effacer la liste récente",
        "Preferences" => "Préférences",
        "Keyboard Shortcuts" => "Raccourcis clavier",
        "Help" => "Aide",
        "About Arbor" => "À propos d’Arbor",
        "Failed to open help" => "Impossible d’ouvrir l’aide",
        "Home Folder" => "Dossier personnel",
        "This Device" => "Cet appareil",
        "{} Available" => "{} disponibles",
        "{} Total" => "{} au total",
        "Back" => "Retour",
        "Refresh" => "Actualiser",
        "Main Menu" => "Menu principal",
        "Devices & Locations" => "Périphériques et emplacements",
        "Loading cached scan…" => "Chargement du scan en cache…",
        "Scanning…" => "Analyse en cours…",
        "Refreshing…" => "Actualisation…",
        "Restored scan from cache ({})" => "Analyse restaurée depuis le cache ({})",
        "{} · {} scanned" => "{} · {} analysés",
        "“{}” is not a valid folder" => "« {} » n’est pas un dossier valide",
        "Could not refresh “{}” — showing cached data" => "Impossible d’actualiser « {} » — affichage des données en cache",
        "Failed to open file" => "Impossible d’ouvrir le fichier",
        "Copied to clipboard" => "Copié dans le presse-papier",
        "Failed to move folder to Trash" => "Impossible de déplacer le dossier vers la Corbeille",
        "Failed to move file to Trash" => "Impossible de déplacer le fichier vers la Corbeille",
        "Restored from Trash" => "Restauré depuis la Corbeille",
        "Failed to restore from Trash: {}" => "Échec de la restauration depuis la Corbeille : {}",
        "Moved to Trash" => "Déplacé dans la Corbeille",
        "Undo" => "Annuler",
        "Open Externally" => "Ouvrir avec une application externe",
        "Copy Path to Clipboard" => "Copier le chemin d’accès",
        "Move to Trash" => "Mettre à la Corbeille",
        "unknown time" => "heure inconnue",
        "1 item" => "1 élément",
        "{} items" => "{} éléments",
        "Unknown" => "Inconnu",
        "Today" => "Aujourd’hui",
        "1 day" => "1 jour",
        "{} days" => "{} jours",
        "<b>Files may take more space than shown</b>" => "<b>Les fichiers peuvent occuper plus d’espace que ce qui est indiqué</b>",
        "Folder" => "Dossier",
        "Size" => "Taille",
        "Contents" => "Contenu",
        "Modified" => "Modifié",
        "Rings Chart" => "Graphique en anneaux",
        "Treemap Chart" => "Treemap",
        "expanded, " => "développé, ",
        "collapsed, " => "réduit, ",
        "Move folder to Trash?" => "Mettre le dossier à la Corbeille ?",
        "Move file to Trash?" => "Mettre le fichier à la Corbeille ?",
        "Folder:" => "Dossier :",
        "File:" => "Fichier :",
        "Path:" => "Chemin :",
        "The folder and all of its contents will be moved to the Trash. You can restore it from the Trash later." => "Le dossier et tout son contenu seront déplacés dans la Corbeille. Vous pourrez le restaurer depuis la Corbeille plus tard.",
        "The file will be moved to the Trash. You can restore it from the Trash later." => "Le fichier sera déplacé dans la Corbeille. Vous pourrez le restaurer depuis la Corbeille plus tard.",
        "Cancel" => "Annuler",
        "Open" => "Ouvrir",
        "Recursively analyze mount points" => "Analyser récursivement les points de montage",
        "Select Folder" => "Sélectionner un dossier",
        "Select Location to Ignore" => "Sélectionner l’emplacement à ignorer",
        "Chart" => "Graphique",
        "Show chart" => "Afficher le graphique",
        "Display the rings and treemap pane beside the item list" => "Afficher le panneau d’anneaux et de treemap à côté de la liste des éléments",
        "Scanning" => "Analyse",
        "Cache scan results" => "Mettre en cache les résultats d’analyse",
        "Re-open recent folders instantly; Refresh re-scans without using the cache" => "Rouvrir instantanément les dossiers récents ; Actualiser réanalyse sans utiliser le cache",
        "Locations to Ignore" => "Emplacements ignorés",
        "Ignored locations are excluded from scans." => "Les emplacements ignorés sont exclus des analyses.",
        "+ Add Location" => "+ Ajouter un emplacement",
        "Remove" => "Supprimer",
        "Implementation" => "Implémentation",
        "Team B — independent clean-room implementation" => "Team B — implémentation clean-room indépendante",
        "General" => "Général",
        "Show Help" => "Afficher l’aide",
        "Open Main Menu" => "Ouvrir le menu principal",
        "Quit" => "Quitter",
        "Show Keyboard Shortcuts" => "Afficher les raccourcis clavier",
        "Show Preferences" => "Afficher les préférences",
        "Scan Folder" => "Analyser un dossier",
        "Refresh Current Location" => "Actualiser l’emplacement actuel",
                "Rings chart" => "Graphique en anneaux",
        "Rings chart, {}" => "Graphique en anneaux, {}",
        "Rings chart, total {}; top items: {}" => "Graphique en anneaux, total {} ; principaux éléments : {}",
        "Treemap chart" => "Treemap",
        "Treemap of {}, total {}" => "Treemap de {}, total {}",
        "{}: {} ({})" => "{} : {} ({})",
_ => return None,
    })
}

fn es(key: &'static str) -> Option<&'static str> {
    Some(match key {
        "Scan Folder…" => "Analizar carpeta…",
        "Clear Recent List" => "Borrar lista reciente",
        "Preferences" => "Preferencias",
        "Keyboard Shortcuts" => "Atajos de teclado",
        "Help" => "Ayuda",
        "About Arbor" => "Acerca de Arbor",
        "Failed to open help" => "No se pudo abrir la ayuda",
        "Home Folder" => "Carpeta personal",
        "This Device" => "Este dispositivo",
        "{} Available" => "{} disponibles",
        "{} Total" => "{} en total",
        "Back" => "Atrás",
        "Refresh" => "Actualizar",
        "Main Menu" => "Menú principal",
        "Devices & Locations" => "Dispositivos y ubicaciones",
        "Loading cached scan…" => "Cargando análisis en caché…",
        "Scanning…" => "Analizando…",
        "Refreshing…" => "Actualizando…",
        "Restored scan from cache ({})" => "Análisis restaurado desde la caché ({})",
        "{} · {} scanned" => "{} · {} analizados",
        "“{}” is not a valid folder" => "«{}» no es una carpeta válida",
        "Could not refresh “{}” — showing cached data" => "No se pudo actualizar «{}» — mostrando datos en caché",
        "Failed to open file" => "No se pudo abrir el archivo",
        "Copied to clipboard" => "Copiado al portapapeles",
        "Failed to move folder to Trash" => "No se pudo mover la carpeta a la Papelera",
        "Failed to move file to Trash" => "No se pudo mover el archivo a la Papelera",
        "Restored from Trash" => "Restaurado desde la Papelera",
        "Failed to restore from Trash: {}" => "No se pudo restaurar desde la Papelera: {}",
        "Moved to Trash" => "Movido a la Papelera",
        "Undo" => "Deshacer",
        "Open Externally" => "Abrir con una aplicación externa",
        "Copy Path to Clipboard" => "Copiar ruta al portapapeles",
        "Move to Trash" => "Mover a la Papelera",
        "unknown time" => "hora desconocida",
        "1 item" => "1 elemento",
        "{} items" => "{} elementos",
        "Unknown" => "Desconocido",
        "Today" => "Hoy",
        "1 day" => "1 día",
        "{} days" => "{} días",
        "<b>Files may take more space than shown</b>" => "<b>Los archivos pueden ocupar más espacio del que se muestra</b>",
        "Folder" => "Carpeta",
        "Size" => "Tamaño",
        "Contents" => "Contenido",
        "Modified" => "Modificado",
        "Rings Chart" => "Gráfico de anillos",
        "Treemap Chart" => "Treemap",
        "expanded, " => "expandida, ",
        "collapsed, " => "contraída, ",
        "Move folder to Trash?" => "¿Mover la carpeta a la Papelera?",
        "Move file to Trash?" => "¿Mover el archivo a la Papelera?",
        "Folder:" => "Carpeta:",
        "File:" => "Archivo:",
        "Path:" => "Ruta:",
        "The folder and all of its contents will be moved to the Trash. You can restore it from the Trash later." => "La carpeta y todo su contenido se moverán a la Papelera. Puedes restaurarla desde la Papelera más tarde.",
        "The file will be moved to the Trash. You can restore it from the Trash later." => "El archivo se moverá a la Papelera. Puedes restaurarlo desde la Papelera más tarde.",
        "Cancel" => "Cancelar",
        "Open" => "Abrir",
        "Recursively analyze mount points" => "Analizar recursivamente los puntos de montaje",
        "Select Folder" => "Seleccionar carpeta",
        "Select Location to Ignore" => "Seleccionar ubicación a ignorar",
        "Chart" => "Gráfico",
        "Show chart" => "Mostrar gráfico",
        "Display the rings and treemap pane beside the item list" => "Mostrar el panel de anillos y treemap junto a la lista de elementos",
        "Scanning" => "Análisis",
        "Cache scan results" => "Guardar resultados del análisis en caché",
        "Re-open recent folders instantly; Refresh re-scans without using the cache" => "Abrir carpetas recientes al instante; Actualizar vuelve a analizar sin usar la caché",
        "Locations to Ignore" => "Ubicaciones ignoradas",
        "Ignored locations are excluded from scans." => "Las ubicaciones ignoradas se excluyen de los análisis.",
        "+ Add Location" => "+ Añadir ubicación",
        "Remove" => "Eliminar",
        "Implementation" => "Implementación",
        "Team B — independent clean-room implementation" => "Team B — implementación clean-room independiente",
        "General" => "General",
        "Show Help" => "Mostrar ayuda",
        "Open Main Menu" => "Abrir menú principal",
        "Quit" => "Salir",
        "Show Keyboard Shortcuts" => "Mostrar atajos de teclado",
        "Show Preferences" => "Mostrar preferencias",
        "Scan Folder" => "Analizar carpeta",
        "Refresh Current Location" => "Actualizar la ubicación actual",
                "Rings chart" => "Gráfico de anillos",
        "Rings chart, {}" => "Gráfico de anillos, {}",
        "Rings chart, total {}; top items: {}" => "Gráfico de anillos, total {}; elementos principales: {}",
        "Treemap chart" => "Treemap",
        "Treemap of {}, total {}" => "Treemap de {}, total {}",
        "{}: {} ({})" => "{}: {} ({})",
_ => return None,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn trf_substitutes_in_order() {
        assert_eq!(fill("{} items · {} scanned", &["3".into(), "9 B".into()]), "3 items · 9 B scanned");
        assert_eq!(fill("nothing here", &["x".into()]), "nothing here");
    }

    #[test]
    fn english_passthrough() {
        set_for_tests(Lang::English);
        assert_eq!(tr("Scan Folder…"), "Scan Folder…");
    }

    #[test]
    fn polish_and_german_tables_have_quit_entry() {
        assert_eq!(pl("Quit"), Some("Zakończ"));
        assert_eq!(de("Quit"), Some("Beenden"));
        assert_eq!(fr("Quit"), Some("Quitter"));
        assert_eq!(es("Quit"), Some("Salir"));
    }
}
