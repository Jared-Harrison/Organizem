#pragma once
#include <QMainWindow>
#include "searchparams.h"
#include "StorageChartWidget.h"
#include "FolderListWidget.h"
#include "NavigationManager.h"
#include "FileDeleter.h"
#include "FolderCreator.h"
#include "FileSearcher.h"


class GUI : public QMainWindow {
    Q_OBJECT
public:
    GUI(QWidget *parent = nullptr);
    ~GUI();

private slots:
    // Handle clicks
    void onDirectoryDoubleClicked(const QString &path, bool isDirectory);
    void onSelectionChanged(const QString &path, bool isDirectory);
    void onBackClicked();

    // New slots for file operations
    void onDeleteClicked();
    void onCreateFolderClicked();
    void onRefreshClicked();
    void onSearchRequested();

    // Options when search parameters are clicked:
    // void onSearchClicked();

private:
    StorageChartWidget *chartWidget;
    FolderListWidget *listWidget;
    NavigationManager *navigationManager;
    FileDeleter *fileDeleter;
    FolderCreator *folderCreator;
    searchparams *searchWidget;
    // UI elements for file operations
    QPushButton *deleteButton;
    QPushButton *createFolderButton;
    QPushButton *refreshButton;

    // Track selected item
    QString selectedItemPath;
    bool selectedIsDirectory;
    QStringList selectedItemPaths;  // For multi-selection
    bool m_isViewingSearchResults = false;

    // UI handling for what to show
    void setupUI();
    void updateFolder(const QString &path);
    void showFileInfo(const QString &path);

    // Helper methods
    void setupSearch();
    void setupFileOperations();
    void connectFileOperationSignals();


};
