#include "FolderListWidget.h"
#include <QVBoxLayout>

// Constructor to call set up
FolderListWidget::FolderListWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

// sets up the UI and lays out the information for the user
void FolderListWidget::setupUI() {
    QVBoxLayout *layout = new QVBoxLayout(this);

    backButton = new QPushButton("Go Back");
    backButton->setEnabled(false);
    connect(backButton, &QPushButton::clicked,
            this, &FolderListWidget::backButtonClicked);

    listWidget = new QListWidget();
    listWidget->setSelectionMode(QAbstractItemView::ExtendedSelection); // Enable multi-select

    // Double-click to navigate, single-click to select
    connect(listWidget, &QListWidget::itemDoubleClicked,
            this, &FolderListWidget::onItemClicked);
    connect(listWidget, &QListWidget::itemSelectionChanged,
            this, &FolderListWidget::onSelectionChanged);

    layout->addWidget(backButton);
    layout->addWidget(listWidget);
}

// Updates the list of files and directories thats being shown to the user
void FolderListWidget::updateList(const QList<FolderEntry> &entries) {
    listWidget->clear();

    // Sort in descending order
    QList<FolderEntry> sortedEntries = entries;
    std::sort(sortedEntries.begin(), sortedEntries.end(), [](const FolderEntry &a, const FolderEntry &b) {
        return a.size > b.size;
    });
    currentEntries = sortedEntries;

    for (const FolderEntry &entry : sortedEntries) {
        QString sizeStr = FolderAnalyzer::formatSize(entry.size);
        QString displayText = entry.name + " — " + sizeStr;
        listWidget->addItem(displayText);
    }
}

// sets back button to enabled if there is anything left on the stack to return to
void FolderListWidget::setBackButtonEnabled(bool enabled) {
    backButton->setEnabled(enabled);
}

QString FolderListWidget::getSelectedItemPath() const {
    int index = listWidget->currentRow();
    if (index >= 0 && index < currentEntries.size()) {
        return currentEntries[index].fullPath;
    }
    return QString();
}

QStringList FolderListWidget::getSelectedItemPaths() const {
    QStringList paths;
    QList<QListWidgetItem*> selectedItems = listWidget->selectedItems();

    for (QListWidgetItem *item : selectedItems) {
        int index = listWidget->row(item);
        if (index >= 0 && index < currentEntries.size()) {
            paths.append(currentEntries[index].fullPath);
        }
    }

    return paths;
}

int FolderListWidget::getSelectionCount() const {
    return listWidget->selectedItems().count();
}

// Handles when files / directories are clicked
void FolderListWidget::onItemClicked(QListWidgetItem *item) {
    int index = listWidget->row(item);
    if (index >= 0 && index < currentEntries.size()) {
        const FolderEntry &entry = currentEntries[index];
        emit directoryClicked(entry.fullPath, entry.isDirectory);
    }
}

void FolderListWidget::onSelectionChanged() {
    int index = listWidget->currentRow();
    if (index >= 0 && index < currentEntries.size()) {
        const FolderEntry &entry = currentEntries[index];
        emit selectionChanged(entry.fullPath, entry.isDirectory);
    }
}

void FolderListWidget::displaySearchResults(const QList<QFileInfo>& results){
    listWidget->clear();

    for (const QFileInfo &file : results){
        QListWidgetItem *item = new QListWidgetItem(file.fileName());
        item -> setData(Qt::UserRole, file.absoluteFilePath());
        if (file.isDir()){
            item->setIcon(QIcon(":/icons/folder.png"));
        }else {
            item->setIcon(QIcon(":/icons/file.png"));
        }

    listWidget->addItem(item);
    }
}
