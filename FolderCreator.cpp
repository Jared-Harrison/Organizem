#include "FolderCreator.h"
#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>

FolderCreator::FolderCreator(QObject *parent)
    : QObject(parent)
{
}

bool FolderCreator::isValidFolderName(const QString &name, QString &errorMessage) {
    if (name.isEmpty()) {
        errorMessage = "Folder name cannot be empty";
        return false;
    }

    // Check for invalid characters (Windows + Unix)
    QRegularExpression invalidChars(R"([<>:"/\\|?*])");
    if (invalidChars.match(name).hasMatch()) {
        errorMessage = "Folder name contains invalid characters: < > : \" / \\ | ? *";
        return false;
    }

    // Check for reserved names on Windows
    QStringList reservedNames = {"CON", "PRN", "AUX", "NUL",
                                 "COM1", "COM2", "COM3", "COM4", "COM5", "COM6", "COM7", "COM8", "COM9",
                                 "LPT1", "LPT2", "LPT3", "LPT4", "LPT5", "LPT6", "LPT7", "LPT8", "LPT9"};

    if (reservedNames.contains(name.toUpper())) {
        errorMessage = "Folder name is a reserved system name: " + name;
        return false;
    }

    // Check if name is just dots or spaces
    QString trimmed = name.trimmed();
    if (trimmed.isEmpty() || trimmed == "." || trimmed == "..") {
        errorMessage = "Invalid folder name";
        return false;
    }

    return true;
}

bool FolderCreator::folderExists(const QString &path) {
    QDir dir(path);
    return dir.exists();
}

bool FolderCreator::createFolder(const QString &parentPath, const QString &folderName, QString &errorMessage) {
    // Validate folder name
    if (!isValidFolderName(folderName, errorMessage)) {
        return false;
    }

    // Check if parent path exists
    QDir parentDir(parentPath);
    if (!parentDir.exists()) {
        errorMessage = "Parent directory does not exist: " + parentPath;
        return false;
    }

    // Create full path
    QString fullPath = parentDir.filePath(folderName);

    // Check if folder already exists
    if (folderExists(fullPath)) {
        errorMessage = "Folder already exists: " + fullPath;
        return false;
    }

    // Create the folder
    if (!parentDir.mkdir(folderName)) {
        errorMessage = "Failed to create folder: " + fullPath;
        return false;
    }

    return true;
}

bool FolderCreator::createFolderPath(const QString &fullPath, QString &errorMessage) {
    // Check if path already exists
    if (folderExists(fullPath)) {
        errorMessage = "Path already exists: " + fullPath;
        return false;
    }

    // Use mkpath to create all intermediate directories
    QDir dir;
    if (!dir.mkpath(fullPath)) {
        errorMessage = "Failed to create folder path: " + fullPath;
        return false;
    }

    return true;
}

bool FolderCreator::createMultipleFolders(const QString &parentPath, const QStringList &folderNames, QString &errorMessage) {
    // Check if parent path exists
    QDir parentDir(parentPath);
    if (!parentDir.exists()) {
        errorMessage = "Parent directory does not exist: " + parentPath;
        emit creationFailed(parentPath, errorMessage);
        return false;
    }

    int totalFolders = folderNames.size();
    int foldersCreated = 0;
    QStringList failedFolders;

    for (const QString &folderName : folderNames) {
        QString tempError;
        if (createFolder(parentPath, folderName, tempError)) {
            foldersCreated++;
            emit creationProgress(foldersCreated, totalFolders);
        } else {
            failedFolders.append(folderName + " (" + tempError + ")");
        }
    }

    if (foldersCreated == 0) {
        errorMessage = "Failed to create any folders. Errors: " + failedFolders.join("; ");
        return false;
    } else if (!failedFolders.isEmpty()) {
        errorMessage = "Some folders failed to create: " + failedFolders.join("; ");
        return false;
    }

    return true;
}

bool FolderCreator::createFolderWithPermissions(const QString &parentPath, const QString &folderName,
                                                int permissions, QString &errorMessage) {
    // First create the folder normally
    if (!createFolder(parentPath, folderName, errorMessage)) {
        return false;
    }

    // Set permissions (Unix-like systems only)
    QString fullPath = QDir(parentPath).filePath(folderName);
    QFile folder(fullPath);

    if (!folder.setPermissions(static_cast<QFile::Permissions>(permissions))) {
        errorMessage = "Folder created but failed to set permissions: " + fullPath;
        return false;
    }

    return true;
}

bool FolderCreator::createFolderAndMoveItems(const QString &parentPath, const QString &folderName,
                                             const QStringList &itemsToMove, QString &errorMessage) {
    // First create the new folder
    if (!createFolder(parentPath, folderName, errorMessage)) {
        return false;
    }

    QString newFolderPath = QDir(parentPath).filePath(folderName);
    QDir newFolder(newFolderPath);

    // Move each selected item into the new folder
    QStringList failedMoves;
    for (const QString &itemPath : itemsToMove) {
        QFileInfo itemInfo(itemPath);
        QString itemName = itemInfo.fileName();
        QString destinationPath = newFolder.filePath(itemName);

        // Check if destination already exists
        if (QFileInfo::exists(destinationPath)) {
            failedMoves.append(itemName + " (destination exists)");
            continue;
        }

        // Move/rename the item
        if (!QFile::rename(itemPath, destinationPath)) {
            failedMoves.append(itemName + " (move failed)");
        }
    }

    // Report any failures
    if (!failedMoves.isEmpty()) {
        errorMessage = "Folder created but some items failed to move: " + failedMoves.join(", ");
        return false;
    }

    return true;
}
