#include "searchparams.h"

searchparams::searchparams(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}
// Sets up UI boxes for input's and implements builder pattern
void searchparams::setupUI() {
    QVBoxLayout *layout = new QVBoxLayout(this);
    QHBoxLayout *topLayout = new QHBoxLayout();
    QHBoxLayout *midLayout = new QHBoxLayout();
    QGridLayout *bottomLayout = new QGridLayout();
    // Name input box
    fileNameEdit = new QLineEdit();
    fileNameEdit->setPlaceholderText("File name...");
    topLayout->addWidget(fileNameEdit);

    // Extension input box
    extensionEdit = new QLineEdit();
    extensionEdit->setPlaceholderText("Extension (.pdf, .txt)");
    midLayout->addWidget(extensionEdit);

    // Maximum size input
    minSizeSpinBox = new QSpinBox();
    minSizeSpinBox->setRange(-1, 1000000000);
    minSizeSpinBox->setPrefix("Enter minimum size: ");
    minSizeSpinBox->setValue(-1);
    bottomLayout->addWidget(minSizeSpinBox, 0, 0);

    minSizeUnitCombo = new QComboBox();
    minSizeUnitCombo->addItems({"B", "KB", "MB", "GB", "TB"});
    bottomLayout->addWidget(minSizeUnitCombo, 0, 1);

    // Minimum size input
    maxSizeSpinBox = new QSpinBox();
    maxSizeSpinBox->setRange(-1, 1000000000);
    maxSizeSpinBox->setPrefix("Enter maximum size: ");
    maxSizeSpinBox->setValue(-1);
    bottomLayout->addWidget(maxSizeSpinBox, 0, 2);

    maxSizeUnitCombo = new QComboBox();
    maxSizeUnitCombo->addItems({"B", "KB", "MB", "GB", "TB"});
    bottomLayout->addWidget(maxSizeUnitCombo, 0, 3);

    QHBoxLayout *startLayout = new QHBoxLayout(); // Small sub-layout

    // Start date setup
    useStartDate = new QCheckBox("Start Date:");
    useStartDate->setChecked(false); // Default to off

    startDateEdit = new QDateEdit();
    startDateEdit->setCalendarPopup(true);
    startDateEdit->setDate(QDate::currentDate());
    startDateEdit->setEnabled(false);

    connect(useStartDate, &QCheckBox::toggled, startDateEdit, &QWidget::setEnabled);

    startLayout->addWidget(useStartDate);
    startLayout->addWidget(startDateEdit);
    bottomLayout->addLayout(startLayout, 1, 0, 1, 2);

    // End date setup
    QHBoxLayout *endLayout = new QHBoxLayout();

    useEndDate = new QCheckBox("End Date:");
    useEndDate->setChecked(false);

    endDateEdit = new QDateEdit();
    endDateEdit->setCalendarPopup(true);
    endDateEdit->setDate(QDate::currentDate());
    endDateEdit->setEnabled(false);

    connect(useEndDate, &QCheckBox::toggled, endDateEdit, &QWidget::setEnabled);

    endLayout->addWidget(useEndDate);
    endLayout->addWidget(endDateEdit);
    bottomLayout->addLayout(endLayout, 1, 2, 1, 2);

    // Recursive option
    subfolderCheckbox = new QCheckBox("Recursive");
    subfolderCheckbox->setChecked(true);
    bottomLayout->addWidget(subfolderCheckbox, 1, 4);

    // Case sensitive option
    caseCheckbox = new QCheckBox("Case Sensitive");
    bottomLayout->addWidget(caseCheckbox, 1, 5);

    // Search button implementing these parameters
    searchButton = new QPushButton("Search");
    bottomLayout->addWidget(searchButton, 1, 6);

    layout->addLayout(topLayout,1);
    layout->addLayout(midLayout,1);
    layout->addLayout(bottomLayout,1);

    connect(searchButton, &QPushButton::clicked, this, &searchparams::searchRequested);
}

// Change return type to match what the Builder produces
SearchCriteriaBuilder::SearchCriteria searchparams::getCriteria(const QString &currentPath) const {

    SearchCriteriaBuilder builder;

    QString extText = extensionEdit->text();
    QStringList extList;

    if (!extText.isEmpty()) {
        // Split and skip empty parts (handles "pdf,,txt" or just "")
        extList = extText.split(",", Qt::SkipEmptyParts);
    }

    // 1. Basic Fields - Chaining (Fluent Interface)
    builder.withSearchTerm(fileNameEdit->text())
        .withExtensions(extList)
        .caseSensitive(caseCheckbox->isChecked())
        .searchingSubdirectories(subfolderCheckbox->isChecked())
        .inPath(currentPath);

    // 2. Handle Size Logic (UI Units -> Builder Bytes)
    qint64 minBytes = minSizeSpinBox->value() == -1
                          ? -1
                          : convertToBytes(minSizeSpinBox->value(), minSizeUnitCombo->currentText());

    qint64 maxBytes = maxSizeSpinBox->value() == -1
                          ? -1
                          : convertToBytes(maxSizeSpinBox->value(), maxSizeUnitCombo->currentText());

    builder.withMinSize(minBytes)
        .withMaxSize(maxBytes);

    // 3. Handle Date Logic if selected
    if (useStartDate->isChecked()) {
        builder.withStartDate(startDateEdit->date());
    }

    if (useEndDate->isChecked()) {
        builder.withEndDate(endDateEdit->date());
    }

    // 3. Build and Return
    return builder.build();
}

// Helper function to handle the math
qint64 searchparams::convertToBytes(int value, QString unit) const {
    qint64 bytes = static_cast<qint64>(value);
    if (unit == "KB") bytes *= 1024;
    else if (unit == "MB") bytes *= 1024 * 1024;
    else if (unit == "GB") bytes *= 1024 * 1024 * 1024;
    else if (unit == "TB") bytes *= 1024LL * 1024 * 1024 * 1024;
    return bytes;
}
