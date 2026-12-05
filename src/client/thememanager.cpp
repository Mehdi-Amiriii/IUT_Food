#include "thememanager.h"

#include <QApplication>
#include <QSettings>

QString ThemeManager::s_current = QStringLiteral("light");

namespace {

// A warm, food-first palette inspired by modern ordering products.
// Keep selectors generic so existing dialogs and dynamically-built
// restaurant/admin screens inherit the same design language.
const char *kLightTheme = R"(
* { font-family: "Vazirmatn", "Segoe UI"; }
QWidget {
    background-color: #f7f7f4;
    color: #242a24;
    font-size: 13px;
    selection-background-color: #e86f35;
    selection-color: #ffffff;
}
QMainWindow, QDialog { background-color: #f7f7f4; }
QLabel { background: transparent; }
QPushButton {
    background-color: #e86f35;
    color: #ffffff;
    border: 1px solid #e86f35;
    border-radius: 10px;
    padding: 9px 18px;
    min-height: 20px;
    font-weight: 600;
}
QPushButton:hover { background-color: #d95f28; border-color: #d95f28; }
QPushButton:pressed { background-color: #bd4d1e; }
QPushButton:disabled { background-color: #e5e5df; border-color: #e5e5df; color: #a4a69e; }
QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QTextEdit, QPlainTextEdit {
    background-color: #ffffff;
    color: #242a24;
    border: 1px solid #e4e5df;
    border-radius: 10px;
    padding: 9px 12px;
    selection-background-color: #e86f35;
}
QLineEdit:focus, QSpinBox:focus, QComboBox:focus, QTextEdit:focus {
    border: 1px solid #e86f35;
}
QListWidget, QTableWidget, QTreeWidget, QTableView {
    background-color: #ffffff;
    alternate-background-color: #fafaf7;
    border: 1px solid #e8e9e3;
    border-radius: 12px;
    gridline-color: #eff0eb;
}
QListWidget::item { padding: 9px; border-radius: 6px; }
QListWidget::item:selected, QTableView::item:selected, QTableWidget::item:selected {
    background-color: #fff0e8;
    color: #9f431d;
}
QHeaderView::section {
    background-color: #f3f4ef;
    color: #656b60;
    border: none;
    border-bottom: 1px solid #e5e7df;
    padding: 10px 8px;
    font-weight: 600;
}
QMenu {
    background-color: #ffffff;
    color: #242a24;
    border: 1px solid #e5e7df;
    border-radius: 10px;
    padding: 5px;
}
QMenu::item { padding: 8px 26px; border-radius: 6px; }
QMenu::item:selected { background-color: #fff0e8; color: #a84720; }
QMenuBar { background-color: #ffffff; color: #343a32; border-bottom: 1px solid #ecece6; }
QMenuBar::item { padding: 7px 12px; }
QMenuBar::item:selected { background-color: #fff0e8; color: #a84720; }
QToolBar { background-color: #ffffff; border: none; border-bottom: 1px solid #ecece6; spacing: 8px; padding: 8px 12px; }
QToolButton { background: transparent; border: none; border-radius: 8px; padding: 8px 12px; color: #42483f; }
QToolButton:hover { background: #fff0e8; color: #a84720; }
QTabWidget::pane { border: 1px solid #e5e7df; border-radius: 12px; background: #ffffff; }
QTabBar::tab { background: #f0f1ec; color: #62685e; padding: 10px 20px; border-top-left-radius: 8px; border-top-right-radius: 8px; margin-right: 3px; }
QTabBar::tab:selected { background: #ffffff; color: #d85e2b; font-weight: 700; }
QStatusBar { background-color: #ffffff; color: #687064; border-top: 1px solid #ecece6; }
QGroupBox { border: 1px solid #e5e7df; border-radius: 12px; margin-top: 16px; padding: 12px; background: #ffffff; }
QGroupBox::title { subcontrol-origin: margin; left: 14px; padding: 0 5px; color: #d85e2b; font-weight: 700; }
QScrollBar:vertical { background: transparent; width: 10px; margin: 0; }
QScrollBar::handle:vertical { background: #d9dbd2; border-radius: 5px; min-height: 28px; }
QScrollBar::handle:vertical:hover { background: #bfc2b6; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 0; }
QScrollBar::handle:horizontal { background: #d9dbd2; border-radius: 5px; min-width: 28px; }
QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }
QToolTip { background: #242a24; color: #ffffff; border: none; padding: 6px 9px; border-radius: 5px; }
QFrame#heroPanel { background-color: #263b2d; border: none; border-radius: 24px; }
QFrame#roleCard { background-color: #ffffff; border: 1px solid #e8e9e3; border-radius: 16px; }
QFrame#roleCard:hover { border: 1px solid #efb08f; }
QLabel#brandLabel { color: #e86f35; font-size: 18px; font-weight: 800; }
QLabel#heroEyebrow { color: #f4b58f; font-size: 12px; font-weight: 700; }
QLabel#heroTitle { color: #ffffff; font-size: 27px; font-weight: 800; }
QLabel#heroDescription { color: #dce5da; font-size: 13px; }
QLabel#sectionTitle { color: #242a24; font-size: 23px; font-weight: 800; }
QLabel#mutedLabel { color: #7d8478; }
QLabel#roleIcon { color: #e86f35; font-size: 24px; font-weight: 700; }
QPushButton#primaryRoleButton { background: #e86f35; border-radius: 9px; }
QPushButton#secondaryRoleButton { background: #fff0e8; color: #b34e24; border: 1px solid #f6ddcf; }
QPushButton#secondaryRoleButton:hover { background: #ffe4d5; }
QFrame#dashboardHeader { background: #263b2d; border: none; border-radius: 22px; }
QFrame#heroBadge { background: rgba(255,255,255,0.10); border: 1px solid rgba(255,255,255,0.20); border-radius: 18px; }
QLabel#heroBadgeIcon { color: #ffc49f; font-size: 34px; font-weight: 800; }
QLabel#heroBadgeText { color: #ffffff; font-size: 14px; font-weight: 700; }
QLabel#pageTitle { color: #242a24; font-size: 25px; font-weight: 800; }
QLabel#pageSubtitle { color: #7d8478; font-size: 12px; }
QLabel#sectionTitle { color: #242a24; font-size: 19px; font-weight: 800; }
QLabel#cardTitle { color: #30382f; font-size: 15px; font-weight: 800; }
QFrame#dashboardCard { background: #ffffff; border: 1px solid #e8e9e3; border-radius: 15px; }
QFrame#dashboardCard:hover { border: 1px solid #efb08f; }
QPushButton#categoryChip { background: #ffffff; color: #555d52; border: 1px solid #e5e7df; border-radius: 18px; padding: 9px 20px; min-height: 22px; }
QPushButton#categoryChip:hover { background: #fff0e8; color: #a84720; border-color: #efc3aa; }
QPushButton#heroActionButton { background: #ffffff; color: #a84720; border: none; border-radius: 9px; padding: 10px 18px; max-width: 190px; }
QPushButton#heroActionButton:hover { background: #fff0e8; }
QPushButton#primaryActionButton { min-width: 145px; }
QPushButton#secondaryActionButton { background: #fff0e8; color: #a84720; border: 1px solid #f3d9ca; }
QPushButton#secondaryActionButton:hover { background: #ffe4d5; }
QFrame#sectionPanel { background: #ffffff; border: 1px solid #e8e9e3; border-radius: 14px; }
QLabel#pageHeaderTitle { color: #242a24; font-size: 23px; font-weight: 800; }
QLabel#pageHeaderSubtitle { color: #7d8478; font-size: 12px; }
QLabel#connectionStatus { color: #27794a; background: #e7f5eb; border-radius: 10px; padding: 7px 12px; font-weight: 700; }
QListWidget#profileNavigation { background: #ffffff; border: 1px solid #e8e9e3; border-radius: 14px; padding: 8px; }
QListWidget#profileNavigation::item { padding: 13px 12px; border-radius: 9px; margin: 3px 0; }
QListWidget#profileNavigation::item:selected { background: #fff0e8; color: #a84720; font-weight: 700; }
QWidget#MenuItemWidget, QWidget#RestaurantItemWidget { background: #ffffff; border: 1px solid #e8e9e3; border-radius: 12px; }
QWidget#MenuItemWidget:hover, QWidget#RestaurantItemWidget:hover { border: 1px solid #efb08f; }
QLabel#nameLabel { color: #30382f; font-size: 14px; font-weight: 700; }
QLabel#descLabel, QLabel#restaurantLabel, QLabel#typeLabel, QLabel#locationLabel { color: #7d8478; }
QLabel#priceLabel { color: #d85e2b; font-weight: 800; }
QListView { background: #ffffff; border: 1px solid #e8e9e3; border-radius: 14px; padding: 8px; }
QListView::item { padding: 12px; border-bottom: 1px solid #f0f1ec; }
QListView::item:selected { background: #fff0e8; color: #a84720; }
QDialogButtonBox { border-top: 1px solid #e8e9e3; padding-top: 12px; }
QGroupBox { padding-top: 16px; }
QLabel#messageLabel { color: #b64c2b; background: #fff0e8; border-radius: 8px; padding: 8px; }
QLabel#walletBalanceLabel { color: #d85e2b; font-size: 25px; font-weight: 800; }
)";

const char *kDarkTheme = R"(
* { font-family: "Vazirmatn", "Segoe UI"; }
QWidget {
    background-color: #171d19;
    color: #edf0e9;
    font-size: 13px;
    selection-background-color: #ed8048;
    selection-color: #ffffff;
}
QMainWindow, QDialog { background-color: #171d19; }
QLabel { background: transparent; }
QPushButton { background: #e87942; color: #ffffff; border: 1px solid #e87942; border-radius: 10px; padding: 9px 18px; min-height: 20px; font-weight: 600; }
QPushButton:hover { background: #f08a55; }
QPushButton:pressed { background: #c85d2c; }
QPushButton:disabled { background: #303832; border-color: #303832; color: #788178; }
QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QTextEdit, QPlainTextEdit { background: #202923; color: #edf0e9; border: 1px solid #364239; border-radius: 10px; padding: 9px 12px; }
QLineEdit:focus, QSpinBox:focus, QComboBox:focus, QTextEdit:focus { border: 1px solid #e87942; }
QListWidget, QTableWidget, QTreeWidget, QTableView { background: #1d2620; alternate-background-color: #222c25; border: 1px solid #364239; border-radius: 12px; gridline-color: #303b33; }
QListWidget::item { padding: 9px; }
QListWidget::item:selected, QTableView::item:selected, QTableWidget::item:selected { background: #493126; color: #ffd2b8; }
QHeaderView::section { background: #252f28; color: #c1cbbf; border: none; border-bottom: 1px solid #364239; padding: 10px 8px; font-weight: 600; }
QMenu { background: #202923; color: #edf0e9; border: 1px solid #364239; padding: 5px; }
QMenu::item { padding: 8px 26px; border-radius: 6px; }
QMenu::item:selected { background: #493126; color: #ffd2b8; }
QMenuBar, QToolBar { background: #1d2620; color: #edf0e9; border-bottom: 1px solid #303b33; }
QMenuBar::item { padding: 7px 12px; }
QMenuBar::item:selected, QToolButton:hover { background: #493126; color: #ffd2b8; }
QToolButton { background: transparent; border: none; border-radius: 8px; padding: 8px 12px; color: #d4ddd1; }
QTabWidget::pane { border: 1px solid #364239; border-radius: 12px; background: #1d2620; }
QTabBar::tab { background: #252f28; color: #c1cbbf; padding: 10px 20px; border-top-left-radius: 8px; border-top-right-radius: 8px; margin-right: 3px; }
QTabBar::tab:selected { background: #1d2620; color: #f08a55; font-weight: 700; }
QStatusBar { background: #1d2620; color: #c1cbbf; border-top: 1px solid #303b33; }
QGroupBox { border: 1px solid #364239; border-radius: 12px; margin-top: 16px; padding: 12px; background: #1d2620; }
QGroupBox::title { subcontrol-origin: margin; left: 14px; padding: 0 5px; color: #f08a55; font-weight: 700; }
QScrollBar:vertical { background: transparent; width: 10px; margin: 0; }
QScrollBar::handle:vertical { background: #465348; border-radius: 5px; min-height: 28px; }
QScrollBar::handle:vertical:hover { background: #5a685b; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 0; }
QScrollBar::handle:horizontal { background: #465348; border-radius: 5px; min-width: 28px; }
QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }
QToolTip { background: #edf0e9; color: #171d19; border: none; padding: 6px 9px; }
QFrame#heroPanel { background: #263b2d; border: none; border-radius: 24px; }
QFrame#roleCard { background: #202923; border: 1px solid #364239; border-radius: 16px; }
QFrame#roleCard:hover { border: 1px solid #a85e3b; }
QLabel#brandLabel { color: #f08a55; font-size: 18px; font-weight: 800; }
QLabel#heroEyebrow { color: #f4b58f; font-size: 12px; font-weight: 700; }
QLabel#heroTitle { color: #ffffff; font-size: 27px; font-weight: 800; }
QLabel#heroDescription { color: #dce5da; font-size: 13px; }
QLabel#sectionTitle { color: #edf0e9; font-size: 23px; font-weight: 800; }
QLabel#mutedLabel { color: #a0aa9f; }
QLabel#roleIcon { color: #f08a55; font-size: 24px; font-weight: 700; }
QPushButton#primaryRoleButton { background: #e87942; border-radius: 9px; }
QPushButton#secondaryRoleButton { background: #493126; color: #ffd2b8; border: 1px solid #654331; }
QPushButton#secondaryRoleButton:hover { background: #5a392b; }
QFrame#dashboardHeader { background: #263b2d; border: none; border-radius: 22px; }
QFrame#heroBadge { background: rgba(255,255,255,0.08); border: 1px solid rgba(255,255,255,0.16); border-radius: 18px; }
QLabel#heroBadgeIcon { color: #ffc49f; font-size: 34px; font-weight: 800; }
QLabel#heroBadgeText { color: #ffffff; font-size: 14px; font-weight: 700; }
QLabel#pageTitle { color: #edf0e9; font-size: 25px; font-weight: 800; }
QLabel#pageSubtitle { color: #a0aa9f; font-size: 12px; }
QLabel#sectionTitle { color: #edf0e9; font-size: 19px; font-weight: 800; }
QLabel#cardTitle { color: #edf0e9; font-size: 15px; font-weight: 800; }
QFrame#dashboardCard { background: #202923; border: 1px solid #364239; border-radius: 15px; }
QFrame#dashboardCard:hover { border: 1px solid #a85e3b; }
QPushButton#categoryChip { background: #202923; color: #d4ddd1; border: 1px solid #364239; border-radius: 18px; padding: 9px 20px; min-height: 22px; }
QPushButton#categoryChip:hover { background: #493126; color: #ffd2b8; border-color: #654331; }
QPushButton#heroActionButton { background: #ffffff; color: #a84720; border: none; border-radius: 9px; padding: 10px 18px; max-width: 190px; }
QPushButton#heroActionButton:hover { background: #fff0e8; }
QPushButton#primaryActionButton { min-width: 145px; }
QPushButton#secondaryActionButton { background: #493126; color: #ffd2b8; border: 1px solid #654331; }
QPushButton#secondaryActionButton:hover { background: #5a392b; }
QFrame#sectionPanel { background: #202923; border: 1px solid #364239; border-radius: 14px; }
QLabel#pageHeaderTitle { color: #edf0e9; font-size: 23px; font-weight: 800; }
QLabel#pageHeaderSubtitle { color: #a0aa9f; font-size: 12px; }
QLabel#connectionStatus { color: #a8e1b8; background: #243b2c; border-radius: 10px; padding: 7px 12px; font-weight: 700; }
QListWidget#profileNavigation { background: #202923; border: 1px solid #364239; border-radius: 14px; padding: 8px; }
QListWidget#profileNavigation::item { padding: 13px 12px; border-radius: 9px; margin: 3px 0; }
QListWidget#profileNavigation::item:selected { background: #493126; color: #ffd2b8; font-weight: 700; }
QWidget#MenuItemWidget, QWidget#RestaurantItemWidget { background: #202923; border: 1px solid #364239; border-radius: 12px; }
QWidget#MenuItemWidget:hover, QWidget#RestaurantItemWidget:hover { border: 1px solid #a85e3b; }
QLabel#nameLabel { color: #edf0e9; font-size: 14px; font-weight: 700; }
QLabel#descLabel, QLabel#restaurantLabel, QLabel#typeLabel, QLabel#locationLabel { color: #a0aa9f; }
QLabel#priceLabel { color: #f08a55; font-weight: 800; }
QListView { background: #1d2620; border: 1px solid #364239; border-radius: 14px; padding: 8px; }
QListView::item { padding: 12px; border-bottom: 1px solid #303b33; }
QListView::item:selected { background: #493126; color: #ffd2b8; }
QDialogButtonBox { border-top: 1px solid #364239; padding-top: 12px; }
QGroupBox { padding-top: 16px; }
QLabel#messageLabel { color: #ffc2a7; background: #493126; border-radius: 8px; padding: 8px; }
QLabel#walletBalanceLabel { color: #f08a55; font-size: 25px; font-weight: 800; }
)";

} // namespace

void ThemeManager::init()
{
    QSettings settings;
    apply(settings.value(QStringLiteral("theme"), QStringLiteral("light")).toString());
}

void ThemeManager::apply(const QString &name)
{
    s_current = (name == QLatin1String("dark")) ? QStringLiteral("dark") : QStringLiteral("light");
    if (qApp)
        qApp->setStyleSheet(styleSheetFor(s_current));
    QSettings settings;
    settings.setValue(QStringLiteral("theme"), s_current);
}

void ThemeManager::toggle()
{
    apply(isDark() ? QStringLiteral("light") : QStringLiteral("dark"));
}

QString ThemeManager::current()
{
    return s_current;
}

bool ThemeManager::isDark()
{
    return s_current == QLatin1String("dark");
}

QString ThemeManager::styleSheetFor(const QString &name)
{
    return (name == QLatin1String("dark")) ? QString::fromUtf8(kDarkTheme)
                                           : QString::fromUtf8(kLightTheme);
}
