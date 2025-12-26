#pragma once
#include <QWidget>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <qlabel.h>
#include "FolderAnalyzer.h"


class StorageChartWidget : public QWidget {
    Q_OBJECT

public:
    explicit StorageChartWidget(QWidget *parent = nullptr);

    // Update chart with new folder data
    void updateChart(const QString &folderPath, const QList<FolderEntry> &entries);

private:
    QChartView *chartView;
    QPieSeries *series;

    void setupChart();
};
