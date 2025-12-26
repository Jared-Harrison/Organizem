#pragma once
#include <QString>
#include <QStack>

class NavigationManager {
public:
    NavigationManager() = default;

    // Navigate to a new folder
    void navigateTo(const QString &path);

    // Go back to previous folder
    QString navigateBack();

    // Check if we can go back
    bool canGoBack() const;

    // Get current path
    QString currentPath() const;

    // Clear history
    void clear();

private:
    QString m_currentPath;
    QStack<QString> m_history;
};
