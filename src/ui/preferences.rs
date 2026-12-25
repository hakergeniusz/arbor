//! Preferences dialog: "Locations to Ignore" (docs/01 §6, decision D15).

use std::rc::Rc;

use adw::prelude::*;
use gtk::Align;

use crate::i18n::tr;
use crate::ui::window::{save_settings, ArborUi};

/// Present the Preferences dialog over the main window.
pub fn present(ui: &Rc<ArborUi>) {
    let prefs = adw::PreferencesDialog::new();
    prefs.set_title(tr("Preferences"));
    prefs.set_search_enabled(false);

    let page = adw::PreferencesPage::new();

    // Chart pane visibility (user request beyond the spec: the rings and
    // treemap redraws stall the UI on multi-million-entry trees, so the
    // pane can be disabled entirely; persists in the state file).
    let chart_group = adw::PreferencesGroup::builder()
        .title(tr("Chart"))
        .build();
    let show_chart = adw::SwitchRow::builder()
        .title(tr("Show chart"))
        .subtitle(tr("Display the rings and treemap pane beside the item list"))
        .active(ui.settings.borrow().show_chart)
        .build();
    {
        let ui = ui.clone();
        let row = show_chart.clone();
        show_chart.connect_active_notify(move |_| {
            let on = row.is_active();
            if ui.settings.borrow().show_chart != on {
                ui.settings.borrow_mut().show_chart = on;
                save_settings(&ui.settings.borrow());
                ui.apply_chart_visibility();
            }
        });
    }
    chart_group.add(&show_chart);
    page.add(&chart_group);

    // Scan cache (user request): finished scans persist under the XDG cache
    // so re-opening a folder restores the previous result instantly; the
    // refresh button re-scans from disk when the user wants certainty.
    let cache_group = adw::PreferencesGroup::builder()
        .title(tr("Scanning"))
        .build();
    let cache_scans = adw::SwitchRow::builder()
        .title(tr("Cache scan results"))
        .subtitle(tr("Re-open recent folders instantly; Refresh re-scans without using the cache"))
        .active(ui.settings.borrow().cache_scans)
        .build();
    {
        let ui = ui.clone();
        let row = cache_scans.clone();
        cache_scans.connect_active_notify(move |_| {
            let on = row.is_active();
            if ui.settings.borrow().cache_scans != on {
                ui.settings.borrow_mut().cache_scans = on;
                save_settings(&ui.settings.borrow());
            }
        });
    }
    cache_group.add(&cache_scans);
    page.add(&cache_group);

    let group = adw::PreferencesGroup::builder()
        .title(tr("Locations to Ignore"))
        .description(tr("Ignored locations are excluded from scans."))
        .build();
    page.add(&group);
    prefs.add(&page);

    // Existing ignore entries.
    for path in ui.settings.borrow().ignored.clone() {
        group.add(&ignore_row(ui, &group, path));
    }

    // "+ Add Location" opens a folder chooser (S04).
    let add_btn = gtk::Button::with_label(tr("+ Add Location"));
    add_btn.add_css_class("flat");
    add_btn.set_hexpand(true);
    {
        let ui = ui.clone();
        let group = group.clone();
        add_btn.connect_clicked(move |_| {
            let window = ui.window.clone();
            let ui2 = ui.clone();
            let group2 = group.clone();
            super::chooser::choose_folder(
                &window,
                tr("Select Location to Ignore"),
                false,
                move |outcome| {
                    if let super::chooser::Outcome::Chosen(path, _) = outcome {
                        let path_str = path.display().to_string();
                        ui2.settings.borrow_mut().add_ignored(&path_str);
                        group2.add(&ignore_row(&ui2, &group2, path_str));
                        ui2.refresh_start_page();
                    }
                },
            );
        });
    }
    group.add(&add_btn);

    prefs.present(Some(&ui.window));
}

/// One ignore entry row with a remove button.
fn ignore_row(
    ui: &Rc<ArborUi>,
    group: &adw::PreferencesGroup,
    path: String,
) -> adw::ActionRow {
    let name = std::path::Path::new(&path)
        .file_name()
        .map(|n| n.to_string_lossy().to_string())
        .unwrap_or_else(|| path.clone());
    let row = adw::ActionRow::builder()
        .title(&name)
        .subtitle(&path)
        .build();

    let remove = gtk::Button::from_icon_name("user-trash-symbolic");
    remove.add_css_class("flat");
    remove.set_tooltip_text(Some(tr("Remove")));
    remove.set_valign(Align::Center);
    let ui = ui.clone();
    let group = group.clone();
    let path_owned = path.clone();
    let row_for_remove = row.clone();
    remove.connect_clicked(move |_| {
        ui.settings.borrow_mut().remove_ignored(&path_owned);
        ui.refresh_start_page();
        group.remove(&row_for_remove);
    });
    row.add_suffix(&remove);
    row
}
