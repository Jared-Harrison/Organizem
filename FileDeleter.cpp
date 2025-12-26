#include "FileDeleter.h"
#include <QFile>
#include <QDir>
#include <QFileInfo>

FileDeleter::FileDeleter(QObject *parent)
    : QObject(parent)
{
}

bool FileDeleter::deleteFile(const QString &filePath, QString &errorMessage) {
    QFile file(filePath);
    if (!file.exists()) {
        errorMessage = "File does not exist: " + filePath;
        return false;
    }

    if (!file.remove()) {
        errorMessage = "Failed to delete file: " + file.errorString();
        return false;
    }

    return true;
}

bool FileDeleter::deleteFolder(const QString &folderPath, QString &errorMessage) {
    QDir dir(folderPath);
    if (!dir.exists()) {
        errorMessage = "Folder does not exist: " + folderPath;
        return false;
    }

    int filesDeleted = 0;
    if (!deleteFolderRecursive(folderPath, errorMessage, filesDeleted)) {
        return false;
    }

    // Remove the now-empty directory
    if (!dir.rmdir(folderPath)) {
        errorMessage = "Failed to remove directory: " + folderPath;
        return false;
    }

    return true;
}

bool FileDeleter::deleteFolderRecursive(const QString &folderPath, QString &errorMessage, int &filesDeleted) {
    QDir dir(folderPath);

    // Get all entries (files and subdirectories)
    QFileInfoList entries = dir.entryInfoList(
        QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System
        );

    for (const QFileInfo &entry : entries) {
        if (entry.isDir()) {
            // Recursively delete subdirectory
            if (!deleteFolderRecursive(entry.absoluteFilePath(), errorMessage, filesDeleted)) {
                return false;
            }
            // Remove the now-empty subdirectory
            if (!dir.rmdir(entry.absoluteFilePath())) {
                errorMessage = "Failed to remove directory: " + entry.absoluteFilePath();
                return false;
            }
        } else {
            // Delete file
            QFile file(entry.absoluteFilePath());
            if (!file.remove()) {
                errorMessage = "Failed to delete file: " + entry.absoluteFilePath() + " - " + file.errorString();
                return false;
            }
            filesDeleted++;
            emit deletionProgress(filesDeleted, -1); // -1 means total unknown
        }
    }

    return true;
}

bool FileDeleter::deleteItem(const QString &path, QString &errorMessage) {
    QFileInfo info(path);

    if (!info.exists()) {
        errorMessage = "Path does not exist: " + path;
        return false;
    }

    if (info.isDir()) {
        return deleteFolder(path, errorMessage);
    } else {
        return deleteFile(path, errorMessage);
    }
}

int FileDeleter::countFilesInFolder(const QString &folderPath) {
    QDir dir(folderPath);
    int count = 0;

    QFileInfoList entries = dir.entryInfoList(
        QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System
        );

    for (const QFileInfo &entry : entries) {
        if (entry.isDir()) {
            count += countFilesInFolder(entry.absoluteFilePath());
        } else {
            count++;
        }
    }

    return count;
}

bool FileDeleter::moveToTrash(const QString &path, QString &errorMessage) {
    // QT 5.15+ SPECIFIC IMPLEMENTATION
    QFileInfo info(path);

    if (!info.exists()) {
        errorMessage = "Path does not exist: " + path;
        return false;
    }

#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    if (info.isDir()) {
        QDir dir(path);
        if (!dir.removeRecursively()) {
            errorMessage = "Failed to move folder to trash: " + path;
            return false;
        }
    } else {
        QFile file(path);
        if (!file.moveToTrash()) {
            errorMessage = "Failed to move file to trash: " + path;
            return false;
        }
    }

    return true;
#endif
}
