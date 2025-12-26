#include "FolderAnalyzer.h"
#include <QDir>
#include <QFileInfoList>

// Calculate folder sizes recursively
qint64 FolderAnalyzer::calculateFolderSize(const QString &path) {
    QDir dir(path);
    qint64 size = 0;
    QFileInfoList list = dir.entryInfoList(
        QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot,
        QDir::DirsFirst
        );
    for (const QFileInfo &info : list) {
        if (info.isDir()) {
            size += calculateFolderSize(info.absoluteFilePath());
        } else {
            size += info.size();
        }
    }
    return size;
}


QList<FolderEntry> FolderAnalyzer::analyzeFolderContents(const QString &path) {
    QDir dir(path);
    QList<FolderEntry> entries;
    QFileInfoList list = dir.entryInfoList(
        QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot,
        QDir::DirsFirst
        );

    for (const QFileInfo &info : list) {
        FolderEntry entry;
        entry.name = info.fileName();
        entry.fullPath = info.absoluteFilePath();
        entry.isDirectory = info.isDir();

        if (info.isDir()) {
            entry.size = calculateFolderSize(info.absoluteFilePath());
        } else {
            entry.size = info.size();
        }

        // Prevent invisible slices in pie chart
        if (entry.size == 0) {
            entry.size = 1;
        }

        entries.append(entry);
    }

    return entries;
}

std::vector<PooledFolderEntry> FolderAnalyzer::analyzeFolderContentsPooled(const QString &path) {
    QDir dir(path);
    std::vector<PooledFolderEntry> entries;
    QFileInfoList list = dir.entryInfoList(
        QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot,
        QDir::DirsFirst
        );

    FolderEntryPool& pool = FolderEntryPool::getInstance();
    entries.reserve(list.size()); // Pre-allocate for efficiency

    for (const QFileInfo &info : list) {
        // Acquire from pool - object is already reset and clean
        PooledFolderEntry entry(pool.acquire());

        // Fill in the data
        entry->name = info.fileName();
        entry->fullPath = info.absoluteFilePath();
        entry->isDirectory = info.isDir();

        if (info.isDir()) {
            entry->size = calculateFolderSize(info.absoluteFilePath());
        } else {
            entry->size = info.size();
        }

        // Prevent invisible slices in pie chart
        if (entry->size == 0) {
            entry->size = 1;
        }

        // Move into vector (transfers ownership)
        entries.push_back(std::move(entry));
    }


    return entries;
}

// Format size to human-readable string
QString FolderAnalyzer::formatSize(qint64 bytes) {
    double size = bytes;
    if (size > (1LL << 30)) {
        return QString::number(size / (1LL << 30), 'f', 2) + " GB";
    } else if (size > (1LL << 20)) {
        return QString::number(size / (1LL << 20), 'f', 2) + " MB";
    } else if (size > (1LL << 10)) {
        return QString::number(size / (1LL << 10), 'f', 2) + " KB";
    } else {
        return QString::number(size) + " B";
    }
}
