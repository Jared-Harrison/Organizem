#ifndef FILESEARCHER_H
#define FILESEARCHER_H

#include <QString>
#include <QList>
#include <QFileInfo>
#include <QDirIterator>

#include "searchparams.h"
#include "folderanalyzer.h"
#include "IFileSystem.h"

class FileSearcher
{
public:
    FileSearcher();
    explicit FileSearcher(IFileSystem* fs);

    // The main search function
    QList<QFileInfo> search(const QString &rootPath,
                            const SearchCriteriaBuilder::SearchCriteria &params);

private:
    // Helper to check if a file matches your specific criteria
    bool matchesCriteria(const QFileInfo &file,
                         const SearchCriteriaBuilder::SearchCriteria &params);

    IFileSystem* m_fs = nullptr;
};

#endif // FILESEARCHER_H
