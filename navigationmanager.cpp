#include "NavigationManager.h"

// Sets path to navigate to
void NavigationManager::navigateTo(const QString &path) {
    if (!m_currentPath.isEmpty()) {
        m_history.push(m_currentPath);
    }
    m_currentPath = path;
}

// Handles backtrack navigation
QString NavigationManager::navigateBack() {
    if (m_history.isEmpty()) {
        return m_currentPath;
    }

    m_currentPath = m_history.pop();
    return m_currentPath;
}

// Checks if stack has an instance to go back on
bool NavigationManager::canGoBack() const {
    return !m_history.isEmpty();
}

// returns current path
QString NavigationManager::currentPath() const {
    return m_currentPath;
}

// clears the stack
void NavigationManager::clear() {
    m_currentPath.clear();
    m_history.clear();
}
