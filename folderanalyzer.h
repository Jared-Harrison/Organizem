#pragma once
#include <QString>
#include <QFileInfo>
#include <QList>
#include <QQueue>
#include <QMutex>
#include <memory>
#include <vector>

struct FolderEntry {
    QString name;
    QString fullPath;
    qint64 size;
    bool isDirectory;

    // Reset method for object pooling
    void reset() {
        name.clear();
        fullPath.clear();
        size = 0;
        isDirectory = false;
    }
};

class FolderEntryPool {
public:
    static FolderEntryPool& getInstance() {
        static FolderEntryPool instance;
        return instance;
    }

    // Acquire an entry from the pool (already reset and ready to use)
    FolderEntry* acquire() {
        QMutexLocker locker(&mutex);

        if (pool.isEmpty()) {
            // Pool exhausted - create new object
            objectsCreated++;
            FolderEntry* entry = new FolderEntry();
            entry->reset(); // Ensure clean state
            return entry;
        }

        // Reuse object from pool
        objectsReused++;
        FolderEntry* entry = pool.dequeue();
        entry->reset(); // Reset before handing out
        return entry;
    }

    // Return an entry to the pool
    void release(FolderEntry* entry) {
        if (!entry) return;

        QMutexLocker locker(&mutex);

        // Limit pool size to prevent unbounded growth
        if (pool.size() < maxPoolSize) {
            entry->reset(); // Clean state before storing
            pool.enqueue(entry);
        } else {
            delete entry;
            objectsDeleted++;
        }
    }

    // Get pool statistics
    int getPoolSize() const {
        QMutexLocker locker(&mutex);
        return pool.size();
    }

    int getObjectsCreated() const { return objectsCreated; }
    int getObjectsReused() const { return objectsReused; }
    int getObjectsDeleted() const { return objectsDeleted; }

    // Clear the pool (for cleanup)
    void clear() {
        QMutexLocker locker(&mutex);
        while (!pool.isEmpty()) {
            delete pool.dequeue();
        }
        objectsDeleted += pool.size();
    }

    // Configure pool size
    void setMaxPoolSize(int size) {
        QMutexLocker locker(&mutex);
        maxPoolSize = size;
    }

private:
    FolderEntryPool() : maxPoolSize(100), objectsCreated(0),
        objectsReused(0), objectsDeleted(0) {}

    ~FolderEntryPool() {
        clear();
    }

    // Delete copy constructor and assignment operator (singleton)
    FolderEntryPool(const FolderEntryPool&) = delete;
    FolderEntryPool& operator=(const FolderEntryPool&) = delete;

    QQueue<FolderEntry*> pool;
    mutable QMutex mutex;  // Thread safety
    int maxPoolSize;

    // Statistics
    int objectsCreated;
    int objectsReused;
    int objectsDeleted;
};

struct FolderEntryDeleter {
    void operator()(FolderEntry* entry) const {
        if (entry) {
            FolderEntryPool::getInstance().release(entry);
        }
    }
};

// Smart pointer that automatically returns to pool
using PooledFolderEntry = std::unique_ptr<FolderEntry, FolderEntryDeleter>;

class FolderAnalyzer {
public:
    FolderAnalyzer() = default;

    // Calculate total size of a folder recursively
    static qint64 calculateFolderSize(const QString &path);

    static QList<FolderEntry> analyzeFolderContents(const QString &path);

    static std::vector<PooledFolderEntry> analyzeFolderContentsPooled(const QString &path);

    // Format size to human-readable string
    static QString formatSize(qint64 bytes);

    // Get pool statistics
    static QString getPoolStatistics() {
        FolderEntryPool& pool = FolderEntryPool::getInstance();
        return QString("Pool Stats - Size: %1, Created: %2, Reused: %3, Deleted: %4")
            .arg(pool.getPoolSize())
            .arg(pool.getObjectsCreated())
            .arg(pool.getObjectsReused())
            .arg(pool.getObjectsDeleted());
    }
};
