#pragma once
#include <QObject>

/**
 * FileFilter - Handles filtering and sorting of file lists
 */
class FileFilter : public QObject {
    Q_OBJECT

public:
    explicit FileFilter(QObject *parent = nullptr);

    // Implementation to be determined

signals:
    // Signals to be added as needed

private:
    // Members to be added as needed
};
