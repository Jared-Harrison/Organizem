#pragma once
#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include "FolderAnalyzer.h"

class FolderListWidget : public QWidget {
    Q_OBJECT
public:
    explicit FolderListWidget(QWidget *parent = nullptr);

    // Update list with folder entries
    void updateList(const QList<FolderEntry> &entries);

    // Enable/disable back button
    void setBackButtonEnabled(bool enabled);

    // Get currently selected item path (returns empty string if none selected)
    QString getSelectedItemPath() const;

    // Get all currently selected item paths
    QStringList getSelectedItemPaths() const;

    // Get number of selected items
    int getSelectionCount() const;

    // Display search results
    void displaySearchResults(const QList<QFileInfo>& results);


signals:
    void directoryClicked(const QString &path, bool isDirectory);
    void backButtonClicked();
    void selectionChanged(const QString &path, bool isDirectory);

private slots:
    void onItemClicked(QListWidgetItem *item);
    void onSelectionChanged();

private:
    QListWidget *listWidget;
    QPushButton *backButton;
    QList<FolderEntry> currentEntries;

    void setupUI();
};
