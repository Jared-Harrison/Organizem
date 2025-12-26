#include "StorageChartWidget.h"
#include <QVBoxLayout>
#include <QChart>
#include <QLegend>
#include <QGraphicsLayout>

// constructor
StorageChartWidget::StorageChartWidget(QWidget *parent)
    : QWidget(parent)
{
    setupChart();
}

// Sets up the chart based on info from the files listed
void StorageChartWidget::setupChart() {
    series = new QPieSeries();

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Storage Usage");

    // Configure legend
    QLegend *legend = chart->legend();
    legend->setVisible(true);
    legend->setAlignment(Qt::AlignRight);
    legend->setMarkerShape(QLegend::MarkerShapeRectangle);
    legend->setLabelColor(Qt::black);

    chart->layout()->setContentsMargins(10, 10, 50, 10);
    chart->setMargins(QMargins(10, 10, 80, 10));

    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(chartView);
}

// updates chart with directory info as new directory is clicked
void StorageChartWidget::updateChart(const QString &folderPath, const QList<FolderEntry> &entries) {
    QChart *chart = chartView->chart();

    // Remove old series
    chart->removeAllSeries();

    // Sort in descending order
    QList<FolderEntry> sortedEntries = entries;
    std::sort(sortedEntries.begin(), sortedEntries.end(), [](const FolderEntry &a, const FolderEntry &b) {
        return a.size > b.size;
    });

    // Calculate total file size
    long long totalBytes = 0;
    for (const FolderEntry &entry : entries) {
        totalBytes += entry.size;
    }
    if (totalBytes==0) totalBytes = 1;

    series = new QPieSeries();

    const int MAX_SLICES = 14;
    long long otherSize = 0;
    int count = 0;

    QVector<QColor> colors = { Qt::red, Qt::green, Qt::blue, Qt::yellow, Qt::cyan, Qt::magenta, Qt::darkYellow, Qt::darkBlue, Qt::darkGreen, Qt::darkRed };

    for (const FolderEntry &entry : sortedEntries) {
        if (count < MAX_SLICES) {
            // Add top items individually
            double percentage = (static_cast<double>(entry.size) / totalBytes) * 100.0;

            QString sizeStr = FolderAnalyzer::formatSize(entry.size);
            QString percentStr = QString::number(percentage, 'f', 1);
            QString displayText = QString("%1 (%2) — %3%")
                                      .arg(entry.name)
                                      .arg(sizeStr)
                                      .arg(percentStr);

            QPieSlice *slice = series->append(displayText, entry.size);
            slice->setLabelVisible(false);
            slice->setBrush(colors[count % colors.size()]);

            count++;
        } else {
            // Accumulate size for "Others"
            otherSize += entry.size;
        }
    }

    // Add "Others" slice if needed
    if (otherSize > 0) {
        double percentage = (static_cast<double>(otherSize) / totalBytes) * 100.0;
        QString sizeStr = FolderAnalyzer::formatSize(otherSize);
        QString percentStr = QString::number(percentage, 'f', 1);
        QString displayText = QString("Others (%1) — %2%")
                                  .arg(sizeStr)
                                  .arg(percentStr);

        QPieSlice *slice = series->append(displayText, otherSize);
        slice->setLabelVisible(false);
        slice->setBrush(Qt::gray);
    }

    chart->addSeries(series);
    QString totalFormatted = FolderAnalyzer::formatSize(totalBytes);
    chart->setTitle("Current Folder: " + folderPath + "\nTotal Size: " + totalFormatted);

}
