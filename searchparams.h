#pragma once
#include "SearchCriteriaBuilder.h"
#include <QWidget>
#include <QLineEdit>
#include <QCheckBox>
#include <QSpinBox>
#include <QComboBox>
#include <QDateEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDir>


class searchparams : public QWidget {
    Q_OBJECT
public:
    searchparams(QWidget *parent = nullptr);

    SearchCriteriaBuilder::SearchCriteria getCriteria(const QString &currentPath) const;

signals:
    // When user select's search, this signal is sent
    void searchRequested();

private:
    // The input fields for search parameters
    QLineEdit *fileNameEdit;
    QLineEdit *extensionEdit;
    QSpinBox *minSizeSpinBox;
    QComboBox *minSizeUnitCombo;
    QSpinBox *maxSizeSpinBox;
    QComboBox *maxSizeUnitCombo;
    QCheckBox *useStartDate;
    QDateEdit *startDateEdit;
    QCheckBox *useEndDate;
    QDateEdit *endDateEdit;
    QCheckBox *subfolderCheckbox;
    QCheckBox *caseCheckbox;
    QPushButton *searchButton;

    void setupUI();
    qint64 convertToBytes(int, QString) const;
};
