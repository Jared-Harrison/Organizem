#pragma once
#include <QObject>
#include <QString>

/**
 * FileDeleter - Handles file and folder deletion operations
 */
class FileDeleter : public QObject {
    Q_OBJECT
public:
    explicit FileDeleter(QObject *parent = nullptr);

    // Delete a single file
    bool deleteFile(const QString &filePath, QString &errorMessage);

    // Delete a folder and all its contents recursively
    bool deleteFolder(const QString &folderPath, QString &errorMessage);

    // Delete file or folder (automatically detects type)
    bool deleteItem(const QString &path, QString &errorMessage);

    // Move to trash/recycle bin instead of permanent deletion (platform-dependent)
    bool moveToTrash(const QString &path, QString &errorMessage);

signals:
    // Emitted when deletion starts
    void deletionStarted(const QString &path);

    // Emitted during folder deletion to show progress
    void deletionProgress(int filesDeleted, int totalFiles);

    // Emitted when deletion completes successfully
    void deletionCompleted(const QString &path);

    // Emitted if deletion fails
    void deletionFailed(const QString &path, const QString &error);

private:
    // Recursive helper to delete folder contents
    bool deleteFolderRecursive(const QString &folderPath, QString &errorMessage, int &filesDeleted);

    // Count total files in a folder (for progress tracking)
    int countFilesInFolder(const QString &folderPath);
};
