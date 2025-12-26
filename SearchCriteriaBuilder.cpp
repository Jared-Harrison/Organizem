#include "SearchCriteriaBuilder.h"
#include "gui.h"

// constuctor to build the complex search field
SearchCriteriaBuilder::SearchCriteriaBuilder() {
    // Set default values
    criteria.searchTerm = "";
    criteria.rootPath = "";
    criteria.searchSubdirectories = true;
    criteria.minSize = -1;  // No limit
    criteria.maxSize = -1;  // No limit
    criteria.caseSensitive = false;
}

SearchCriteriaBuilder& SearchCriteriaBuilder::withSearchTerm(const QString& term) {
    criteria.searchTerm = term;
    return *this;
}

SearchCriteriaBuilder& SearchCriteriaBuilder::withMode(SearchMode mode) {
    return *this;
}

SearchCriteriaBuilder& SearchCriteriaBuilder::inPath(const QString& path) {
    criteria.rootPath = path;
    return *this;
}

SearchCriteriaBuilder& SearchCriteriaBuilder::searchingSubdirectories(bool search) {
    criteria.searchSubdirectories = search;
    return *this;
}

SearchCriteriaBuilder& SearchCriteriaBuilder::withMinSize(qint64 size) {
    criteria.minSize = size;
    return *this;
}

SearchCriteriaBuilder& SearchCriteriaBuilder::withMaxSize(qint64 size) {
    criteria.maxSize = size;
    return *this;
}

SearchCriteriaBuilder& SearchCriteriaBuilder::withExtensions(const QStringList& exts) {
    criteria.extensions = exts;
    return *this;
}

SearchCriteriaBuilder& SearchCriteriaBuilder::caseSensitive(bool sensitive) {
    criteria.caseSensitive = sensitive;
    return *this;
}

SearchCriteriaBuilder& SearchCriteriaBuilder::withStartDate(const QDate& date) {
    criteria.startDate = date;
    return *this;
}

SearchCriteriaBuilder& SearchCriteriaBuilder::withEndDate(const QDate& date) {
    criteria.endDate = date;
    return *this;
}

SearchCriteriaBuilder::SearchCriteria SearchCriteriaBuilder::build() const {
    return criteria;
}
