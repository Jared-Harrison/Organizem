#pragma once
#include <QObject>
#include <QString>

/**
 * FolderCreator - Handles folder creation operations
 */
class FolderCreator : public QObject {
    Q_OBJECT
public:
    explicit FolderCreator(QObject *parent = nullptr);

    // Create a single folder
    bool createFolder(const QString &parentPath, const QString &folderName, QString &errorMessage);

    // Create nested folders (e.g., "parent/child/grandchild")
    bool createFolderPath(const QString &fullPath, QString &errorMessage);

    // Create multiple folders at once in the same parent directory
    bool createMultipleFolders(const QString &parentPath, const QStringList &folderNames, QString &errorMessage);

    // Create a new folder and move selected items into it
    bool createFolderAndMoveItems(const QString &parentPath, const QString &folderName,
                                  const QStringList &itemsToMove, QString &errorMessage);

    // Create folder with specific permissions (Unix-like systems)
    bool createFolderWithPermissions(const QString &parentPath, const QString &folderName,
                                     int permissions, QString &errorMessage);

signals:
    // Emitted when folder creation starts
    void creationStarted(const QString &path);

    // Emitted when a folder is successfully created
    void folderCreated(const QString &path);

    // Emitted when folder creation fails
    void creationFailed(const QString &path, const QString &error);

    // Emitted during batch creation to show progress
    void creationProgress(int foldersCreated, int totalFolders);

private:
    // Validate folder name (no invalid characters)
    bool isValidFolderName(const QString &name, QString &errorMessage);

    // Check if folder already exists
    bool folderExists(const QString &path);
};
