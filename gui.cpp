#include "gui.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>
#include <QInputDialog>
#include <QToolBar>
#include <QStatusBar>
#include <QLineEdit>
#include <QPushButton>
#include <QLineEdit>
#include <QCheckBox>
#include <QSpinBox>
#include <QComboBox>
#include <QDateEdit>


// Constructor
GUI::GUI(QWidget *parent)
    : QMainWindow(parent),
    selectedIsDirectory(false)
{
    navigationManager = new NavigationManager();
    fileDeleter = new FileDeleter(this);
    folderCreator = new FolderCreator(this);

    setupUI();
    setupFileOperations();
    // connectFileOperationSignals();

    // Start in home folder
    QString startPath = QDir::homePath();
    navigationManager->navigateTo(startPath);
    updateFolder(startPath);
}

GUI::~GUI() {
    delete navigationManager;
}

// Sets up the UI with all info given by domain logic classes
void GUI::setupUI() {
    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    QHBoxLayout *bottomLayout = new QHBoxLayout();


    // Create chart widget
    chartWidget = new StorageChartWidget();

    // Create folder list widget
    listWidget = new FolderListWidget();

    // Create a search widget
    searchWidget = new searchparams();

    // Double-click navigates, selection changes enable delete button
    connect(listWidget, &FolderListWidget::directoryClicked,
            this, &GUI::onDirectoryDoubleClicked);
    connect(listWidget, &FolderListWidget::selectionChanged,
            this, &GUI::onSelectionChanged);
    connect(listWidget, &FolderListWidget::backButtonClicked,
            this, &GUI::onBackClicked);
    connect(searchWidget, &searchparams::searchRequested,
            this, &GUI::onSearchRequested);

    // Add widgets to layout
    bottomLayout->addWidget(chartWidget, 2);
    bottomLayout->addWidget(listWidget, 1);

    mainLayout->addWidget(searchWidget, 1);
    mainLayout->addLayout(bottomLayout, 5);

    setCentralWidget(central);
    resize(1100, 600);
}


void GUI::setupFileOperations() {
    // Create a toolbar for file operations
    QToolBar *toolbar = addToolBar("File Operations");
    toolbar->setMovable(false);

    // Create folder button
    createFolderButton = new QPushButton("Create Folder");
    connect(createFolderButton, &QPushButton::clicked, this, &GUI::onCreateFolderClicked);
    toolbar->addWidget(createFolderButton);

    // Delete button
    deleteButton = new QPushButton("Delete Selected");
    deleteButton->setEnabled(false);
    connect(deleteButton, &QPushButton::clicked, this, &GUI::onDeleteClicked);
    toolbar->addWidget(deleteButton);

    // Refresh button
    refreshButton = new QPushButton("Refresh");
    connect(refreshButton, &QPushButton::clicked, this, &GUI::onRefreshClicked);
    toolbar->addWidget(refreshButton);
}

// Updates the folder being shown to the user
void GUI::updateFolder(const QString &path) {
    // Analyze folder contents
    QList<FolderEntry> entries = FolderAnalyzer::analyzeFolderContents(path);

    // Update chart
    chartWidget->updateChart(path, entries);

    // Update list
    listWidget->updateList(entries);

    // Update back button state
    listWidget->setBackButtonEnabled(navigationManager->canGoBack());

    // Clear selection
    selectedItemPath.clear();
    selectedItemPaths.clear();
    deleteButton->setEnabled(false);
    createFolderButton->setText("Create Folder");
}

// Handles selection change (single-click)
void GUI::onSelectionChanged(const QString &path, bool isDirectory) {
    // Store primary selection for single operations
    selectedItemPath = path;
    selectedIsDirectory = isDirectory;

    // Store all selected items for multi-operations
    selectedItemPaths = listWidget->getSelectedItemPaths();

    // Enable delete button if anything is selected
    deleteButton->setEnabled(!selectedItemPaths.isEmpty());

    // Update create folder button text based on selection
    if (selectedItemPaths.size() > 1) {
        createFolderButton->setText(QString("Create Folder with %1 items").arg(selectedItemPaths.size()));
    } else if (selectedItemPaths.size() == 1) {
        createFolderButton->setText("Create Folder with 1 item");
    } else {
        createFolderButton->setText("Create Folder");
    }
}

// Handles the navigation when a directory is double-clicked
void GUI::onDirectoryDoubleClicked(const QString &path, bool isDirectory) {
    if (m_isViewingSearchResults) {
        m_isViewingSearchResults = false;
    }

    navigationManager->navigateTo(path);
    updateFolder(path);
}

// Handles the back click to go up to a parent directory
void GUI::onBackClicked() {
    // Case 1: Looking at search results
    if (m_isViewingSearchResults){
        m_isViewingSearchResults = false;
        updateFolder(navigationManager->currentPath());
    }
    // Case 2: Standard Navigation
    if (navigationManager->canGoBack()){
        QString previousPath = navigationManager->navigateBack();
        updateFolder(previousPath);
    }
}

// Shows file info when clicked
void GUI::showFileInfo(const QString &path) {
    QFileInfo info(path);
    QString details = QString("File: %1\nSize: %2")
                          .arg(info.fileName())
                          .arg(FolderAnalyzer::formatSize(info.size()));
    QMessageBox::information(this, "File Info", details);
}

void GUI::onDeleteClicked() {
    if (selectedItemPaths.isEmpty()) {
        QMessageBox::warning(this, "No Selection", "Please select one or more files or folders to delete.");
        return;
    }

    // Build confirmation message
    QString message;
    if (selectedItemPaths.size() == 1) {
        QFileInfo info(selectedItemPaths.first());
        QString itemName = info.fileName();
        QString itemType = info.isDir() ? "folder" : "file";
        message = QString("Are you sure you want to delete the %1 '%2'?\n\nThis action cannot be undone.")
                      .arg(itemType)
                      .arg(itemName);
    } else {
        message = QString("Are you sure you want to delete %1 selected items?\n\nThis action cannot be undone.")
        .arg(selectedItemPaths.size());
    }

    // Confirm deletion
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Confirm Deletion",
        message,
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        statusBar()->showMessage(QString("Deleting %1 item(s)...").arg(selectedItemPaths.size()));

        int successCount = 0;
        QStringList failedItems;

        for (const QString &path : selectedItemPaths) {
            QString errorMessage;
            if (fileDeleter->deleteItem(path, errorMessage)) {
                successCount++;
            } else {
                QFileInfo info(path);
                failedItems.append(info.fileName() + " (" + errorMessage + ")");
            }
        }

        // Show results
        if (failedItems.isEmpty()) {
            statusBar()->showMessage(QString("Deleted %1 item(s)").arg(successCount), 3000);
        } else {
            statusBar()->showMessage(QString("Deleted %1 item(s), %2 failed")
                                         .arg(successCount)
                                         .arg(failedItems.size()), 3000);
            QMessageBox::warning(this, "Deletion Partially Failed",
                                 "Failed to delete:\n" + failedItems.join("\n"));
        }

        // Clear selection
        selectedItemPaths.clear();
        selectedItemPath.clear();
        deleteButton->setEnabled(false);
        createFolderButton->setText("Create Folder");

        onRefreshClicked(); // Refresh the view
    }
}

void GUI::onCreateFolderClicked() {
    // Get folder name from user
    bool ok;
    QString folderName = QInputDialog::getText(
        this,
        "Create Folder",
        selectedItemPaths.isEmpty()
            ? "Enter folder name:"
            : QString("Enter folder name (will contain %1 selected item(s)):").arg(selectedItemPaths.size()),
        QLineEdit::Normal,
        "",
        &ok
        );

    if (ok && !folderName.isEmpty()) {
        QString currentPath = navigationManager->currentPath();
        statusBar()->showMessage("Creating folder: " + folderName);

        QString errorMessage;
        bool success;

        if (selectedItemPaths.isEmpty()) {
            // No items selected - just create an empty folder
            success = folderCreator->createFolder(currentPath, folderName, errorMessage);
        } else {
            // Items selected - create folder and move them into it
            success = folderCreator->createFolderAndMoveItems(currentPath, folderName,
                                                              selectedItemPaths, errorMessage);
        }

        if (!success) {
            statusBar()->showMessage("Creation failed", 3000);
            QMessageBox::warning(this, "Creation Failed", errorMessage);
        } else {
            if (selectedItemPaths.isEmpty()) {
                statusBar()->showMessage("Created folder: " + folderName, 3000);
            } else {
                statusBar()->showMessage(QString("Created folder with %1 item(s): %2")
                                             .arg(selectedItemPaths.size())
                                             .arg(folderName), 3000);
            }

            // Clear selection
            selectedItemPaths.clear();
            selectedItemPath.clear();
            deleteButton->setEnabled(false);
            createFolderButton->setText("Create Folder");

            onRefreshClicked(); // Refresh the view
        }
    }
}

void GUI::onRefreshClicked() {
    QString currentPath = navigationManager->currentPath();
    updateFolder(currentPath);
    statusBar()->showMessage("Refreshed", 2000);
}

void GUI::onSearchRequested(){

    // run the search
    QString currentPath = navigationManager->currentPath();
    auto criteria = searchWidget->getCriteria(currentPath);
    FileSearcher searcher;
    QList<QFileInfo> results = searcher.search(currentPath, criteria);

    // Trigger search flag for back button
    m_isViewingSearchResults = true;

    // Populate the UI display with serach results
    QList<FolderEntry> viewEntries;
    for (const QFileInfo &info : results){
        FolderEntry entry;

        entry.name = info.fileName();
        entry.fullPath = info.absoluteFilePath();
        entry.size = info.size();
        entry.isDirectory = info.isDir();

        if (entry.isDirectory){
            entry.size = FolderAnalyzer::calculateFolderSize(entry.fullPath);
        } else {
            entry.size = info.size();
        }

        // Add data to the list
        viewEntries.append(entry);
    }

    // Update the UI
    listWidget->updateList(viewEntries);
    statusBar()->showMessage(QString("Found %1 files").arg(results.size()));
    chartWidget->updateChart(currentPath, viewEntries);
    listWidget->setBackButtonEnabled(true);
}



