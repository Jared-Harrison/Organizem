#pragma once

#include <QMainWindow>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QListWidget>
#include <QString>
#include <QStack>
#include <QPushButton>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    QChartView *chartView;
    QPieSeries *series;
    QListWidget *dirList;
    QPushButton *backButton;
    QString currentPath;
    QStack<QString> history; // Store previous paths

    void setupUI();
    void updateFolder(const QString &path);
    qint64 folderSize(const QString &path);

private slots:
    void onDirectoryClicked(QListWidgetItem *item);
    void onBackClicked();
};
