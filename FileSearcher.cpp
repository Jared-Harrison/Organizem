#include "filesearcher.h"
#include <QDebug>
#include <QDir>
#include <QDirIterator>
#include <QDateTime>

FileSearcher::FileSearcher() {}

FileSearcher::FileSearcher(IFileSystem* fs) : m_fs(fs) {}

QList<QFileInfo> FileSearcher::search(const QString &rootPath, const SearchCriteriaBuilder::SearchCriteria &params)
{
    QList<QFileInfo> results;

    // If recursive search
    if (params.searchSubdirectories){
        QDirIterator it(rootPath,
                        QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot,
                        QDirIterator::Subdirectories);

        while (it.hasNext()) {
            QString filePath = it.next();
            QFileInfo fileInfo(filePath);

            if (matchesCriteria(fileInfo, params)) {
                results.append(fileInfo);
            }
        }
    } else {
        QFileInfoList entries;

        if (m_fs) {
            // Google Mock path
            entries = m_fs->listFiles(rootPath);
        } else {
            // Normal application path
            QDir dir(rootPath);
            entries = dir.entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot);
        }

        for (const QFileInfo &fileInfo : entries) {
            if (matchesCriteria(fileInfo, params)) {
                results.append(fileInfo);
            }
        }
    }

    return results;
}

bool FileSearcher::matchesCriteria(const QFileInfo &file, const SearchCriteriaBuilder::SearchCriteria &params)
{
    // Setup Case Sensitivity
    Qt::CaseSensitivity sensitivity = params.caseSensitive ? Qt::CaseSensitive : Qt::CaseInsensitive;

    // File Name Match
    if (!params.searchTerm.isEmpty()) {
        if (!file.fileName().contains(params.searchTerm, sensitivity)) {
            return false;
        }
    }

    // Extension Match
    if (!params.extensions.isEmpty()) {
        bool extensionFound = false;
        QString fileSuffix = file.suffix();

        for (const QString &userExt : params.extensions) {
            QString cleanExt = userExt.trimmed();
            if (cleanExt.startsWith('.')) {
                cleanExt.remove(0, 1);
            }

            if (cleanExt.isEmpty()) continue;

            if (fileSuffix.compare(cleanExt, sensitivity) == 0) {
                extensionFound = true;
                break;
            }
        }

        if (!extensionFound) {
            return false;
        }
    }

    // Size Match
    qint64 fileSize = file.size();

    if (file.isDir()) {
        fileSize = FolderAnalyzer::calculateFolderSize(file.absoluteFilePath());
    }

    // Check Minimum Size
    if (params.minSize != -1) {
        if (fileSize < params.minSize) {
            return false;
        }
    }

    // Check Maximum Size
    if (params.maxSize != -1) {
        if (fileSize > params.maxSize) {
            return false;
        }
    }

    // Match date against the file's Last Modified Date
    QDate fileDate = file.lastModified().date();

    // Check Start Date (if valid)
    if (params.startDate.isValid()) {
        if (fileDate < params.startDate) {
            return false;
        }
    }

    // Check End Date (if valid)
    if (params.endDate.isValid()) {
        if (fileDate > params.endDate) {
            return false;
        }
    }

    // If we passed all gauntlets, the file is a match
    return true;
}
