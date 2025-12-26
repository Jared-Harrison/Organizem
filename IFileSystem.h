#pragma once
#include <QList>
#include <QFileInfo>
#include <QString>

class IFileSystem {
public:
    virtual ~IFileSystem() = default;
    virtual QList<QFileInfo> listFiles(const QString& path) = 0;
};
