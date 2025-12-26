#include "mainwindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QChart>
#include <QPieSlice>
#include <QDir>
#include <QFileInfoList>
#include <QFileInfo>
#include <QDebug>
#include <QGraphicsLayout>
#include <QMessageBox>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();

    // Start in Downloads folder for testing
    currentPath = QDir::homePath() + "/Downloads";
    updateFolder(currentPath);
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    QWidget *central = new QWidget(this);
    QHBoxLayout *layout = new QHBoxLayout(central);

    // Left: Pie chart
    series = new QPieSeries();
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Storage Usage");
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // Right: Vertical layout for back button + list
    QVBoxLayout *rightLayout = new QVBoxLayout();
    backButton = new QPushButton("Go Back");
    backButton->setEnabled(false); // Disabled initially
    connect(backButton, &QPushButton::clicked, this, &MainWindow::onBackClicked);

    dirList = new QListWidget();
    connect(dirList, &QListWidget::itemClicked, this, &MainWindow::onDirectoryClicked);

    rightLayout->addWidget(backButton);
    rightLayout->addWidget(dirList);

    layout->addWidget(chartView, 2);
    layout->addLayout(rightLayout, 1);

    setCentralWidget(central);
    resize(1000, 600);
}

// Recursive folder size calculation
qint64 MainWindow::folderSize(const QString &path) {
    QDir dir(path);
    qint64 size = 0;

    QFileInfoList list = dir.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot, QDir::DirsFirst);
    for (QFileInfo info : list) {
        if (info.isDir()) {
            size += folderSize(info.absoluteFilePath());
        } else {
            size += info.size();
        }
    }
    return size;
}

// Update the chart and directory list
void MainWindow::updateFolder(const QString &path) {
    currentPath = path;

    QDir dir(path);

    // Clear and rebuild chart
    QChart *chart = chartView->chart();
    chart->removeAllSeries();
    series = new QPieSeries();

    QFileInfoList entries = dir.entryInfoList(
        QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot, QDir::DirsFirst);

    // Prepare list of directories with sizes
    struct FolderEntry {
        QString name;
        qint64 size;
    };
    QList<FolderEntry> folderEntries;
    qint64 tempSize = 0;
    for (const QFileInfo &entry : entries) {
        if (entry.isDir()) {
             tempSize = folderSize(entry.absoluteFilePath());
            if (tempSize == 0) tempSize = 1; // prevent invisible slices
        } else {
            tempSize = entry.size();
            if (tempSize == 0) tempSize = 1;
        }
    folderEntries.append({entry.fileName(), tempSize});
    series->append(entry.fileName(), tempSize)->setLabelVisible(false);
    }

    chart->addSeries(series);
    chart->setTitle(path);
    chart->update();

    // Configure legend
    QLegend *legend = chart->legend();
    legend->setVisible(true);
    legend->setAlignment(Qt::AlignRight);
    legend->setMarkerShape(QLegend::MarkerShapeRectangle);
    legend->setLabelColor(Qt::black);

#include <QGraphicsLayout> // make sure this is included at top
    chart->layout()->setContentsMargins(10, 10, 50, 10);
    chart->setMargins(QMargins(10, 10, 80, 10));

    // Update directory list with sizes
    dirList->clear();
    for (const FolderEntry &f : folderEntries) {
        QString sizeStr;
        double size = f.size;
        if (size > (1LL << 30))
            sizeStr = QString::number(size / (1LL << 30), 'f', 2) + " GB";
        else if (size > (1LL << 20))
            sizeStr = QString::number(size / (1LL << 20), 'f', 2) + " MB";
        else if (size > (1LL << 10))
            sizeStr = QString::number(size / (1LL << 10), 'f', 2) + " KB";
        else
            sizeStr = QString::number(size) + " B";

        dirList->addItem(f.name + " — " + sizeStr);
    }

    backButton->setEnabled(!history.isEmpty());
}



// Clicked on a directory
void MainWindow::onDirectoryClicked(QListWidgetItem *item) {
    // Save current path to history

    QString fullText = item->text();
    QStringList parts = fullText.split("—");
    QString name = parts[0].trimmed();
    QString nextPath = QDir(currentPath).filePath(name);
    QFileInfo info(nextPath);
    if (info.isDir()) {
        history.push(currentPath);
        updateFolder(nextPath);
    } else {
        QString details = QString("File: %1\nSize: %2 KB")
        .arg(name)
            .arg(info.size() / 1024.0, 0, 'f', 2);
        QMessageBox::information(this, "File Info", details);
    }
}

// Go back button clicked
void MainWindow::onBackClicked() {
    if (history.isEmpty()) return;

    QString previousPath = history.pop();
    updateFolder(previousPath);
}
