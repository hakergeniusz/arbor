//! Keyboard Shortcuts window (docs/01 §7, docs/08 §2).

use adw::prelude::*;

use crate::i18n::tr;

fn xml_escape(s: &str) -> String {
    s.replace('&', "&amp;").replace('<', "&lt;").replace('>', "&gt;")
}

fn shortcuts_xml() -> String {
    let item = |title: &str, accelerator: &str| {
        format!(
            "<child><object class=\"AdwShortcutsItem\">\
               <property name=\"title\" translatable=\"no\">{}</property>\
               <property name=\"accelerator\">{}</property>\
             </object></child>",
            xml_escape(title), accelerator
        )
    };
    let section = |title: &str, items: &[(String, &str)]| {
        let items: String = items
            .iter()
            .map(|(t, a)| item(t, a))
            .collect();
        format!(
            "<child><object class=\"AdwShortcutsSection\">\
               <property name=\"title\" translatable=\"no\">{}</property>\
               {items}\
             </object></child>",
            xml_escape(title)
        )
    };
    let general = [
        (tr("Show Help"), "F1"),
        (tr("Open Main Menu"), "F10"),
        (tr("Quit"), "&lt;Ctrl&gt;Q"),
        (tr("Show Keyboard Shortcuts"), "&lt;Ctrl&gt;question"),
        (tr("Show Preferences"), "&lt;Ctrl&gt;comma"),
    ];
    let scanning = [
        (tr("Scan Folder"), "&lt;Ctrl&gt;O"),
        (tr("Refresh Current Location"), "&lt;Ctrl&gt;R"),
    ];
    let general: Vec<(String, &str)> = general
        .iter()
        .map(|(t, a)| (t.to_string(), *a))
        .collect();
    let scanning: Vec<(String, &str)> = scanning
        .iter()
        .map(|(t, a)| (t.to_string(), *a))
        .collect();
    format!(
        "<interface><object class=\"AdwShortcutsDialog\" id=\"shortcuts\">{}{}</object></interface>",
        section(tr("General"), &general),
        section(tr("Scanning"), &scanning),
    )
}

/// Present the shortcuts dialog over `parent`.
pub fn present(parent: &impl gtk::prelude::IsA<gtk::Widget>) {
    let xml = shortcuts_xml();
    let builder = gtk::Builder::from_string(&xml);
    let dialog = builder
        .object::<adw::ShortcutsDialog>("shortcuts")
        .expect("shortcuts dialog must exist in embedded UI definition");
    dialog.present(Some(parent));
}
