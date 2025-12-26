#pragma once
#include <QString>
#include <QStringList>

/**
 * Builder Pattern Implementation for Search Criteria
 * Makes it easy to construct search configurations with many optional parameters
 */
#include <QDate>
class SearchCriteriaBuilder {
public:
    enum SearchMode {
        PartialMatch,
        Wildcard,
        RegularExpression
    };

    struct SearchCriteria {
        QString searchTerm;
        QString rootPath;
        bool searchSubdirectories;
        qint64 minSize;
        qint64 maxSize;
        QStringList extensions;
        bool caseSensitive;
        QDate startDate;
        QDate endDate;
    };

    SearchCriteriaBuilder();

    // Builder methods - each returns *this for chaining
    SearchCriteriaBuilder& withSearchTerm(const QString& term);
    SearchCriteriaBuilder& withMode(SearchMode mode);
    SearchCriteriaBuilder& inPath(const QString& path);
    SearchCriteriaBuilder& searchingSubdirectories(bool search);
    SearchCriteriaBuilder& withMinSize(qint64 size);
    SearchCriteriaBuilder& withMaxSize(qint64 size);
    SearchCriteriaBuilder& withExtensions(const QStringList& exts);
    SearchCriteriaBuilder& caseSensitive(bool sensitive);
    SearchCriteriaBuilder& withStartDate(const QDate& date);
    SearchCriteriaBuilder& withEndDate(const QDate& date);

    // Build final object
    SearchCriteria build() const;

private:
    SearchCriteria criteria;
};
