#ifndef SEARCHCRITERIA_H
#define SEARCHCRITERIA_H
#include <QWidget>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QDateTime>
struct searchCriteria{
    QString searchTerm;
    QString rootPath;

    QStringList extensions;

    qint64 maxSize;
    qint64 minSize;

    QDateTime createdAfter;
    QDateTime createdBefore;

    bool searchSubdirectories;
    bool caseSensitive;

};

#endif // SEARCHCRITERIA_H
