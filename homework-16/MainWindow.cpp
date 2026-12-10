#include "MainWindow.hpp"
#include <QCheckBox>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <utility>

MainWindow::MainWindow() {
    setWindowTitle(QStringLiteral("Qt Widgets — задания 1 и 2"));
    resize(560, 300);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(16);

    auto* transferGroup = new QGroupBox(QStringLiteral("1. Перекидывание текста"));
    auto* transferRow = new QHBoxLayout(transferGroup);
    auto* left = new QLineEdit;
    auto* right = new QLineEdit;
    auto* arrow = new QPushButton(QStringLiteral("→"));
    left->setPlaceholderText(QStringLiteral("Первое поле"));
    right->setPlaceholderText(QStringLiteral("Второе поле"));
    arrow->setFixedWidth(48);
    transferRow->addWidget(left);
    transferRow->addWidget(arrow);
    transferRow->addWidget(right);
    layout->addWidget(transferGroup);

    // После переноса источник и назначение меняются местами.
    connect(arrow, &QPushButton::clicked, this,
            [left, arrow, source = left, destination = right]() mutable {
        destination->setText(source->text());
        source->clear();
        std::swap(source, destination);
        arrow->setText(source == left ? QStringLiteral("→") : QStringLiteral("←"));
    });

    auto* visibilityGroup = new QGroupBox(QStringLiteral("2. Видимость виджетов"));
    auto* visibilityGrid = new QGridLayout(visibilityGroup);
    visibilityGrid->setColumnStretch(1, 1);
    layout->addWidget(visibilityGroup);
    layout->addStretch();

    QWidget* widgets[] = {
        new QLabel(QStringLiteral("Пример надписи")),
        new QLineEdit(QStringLiteral("Пример текста")),
        new QSpinBox
    };
    const QString labels[] = {
        QStringLiteral("Надпись"),
        QStringLiteral("Поле ввода"),
        QStringLiteral("Счётчик")
    };

    for (int row = 0; row < 3; ++row) {
        auto* checkBox = new QCheckBox(labels[row]);
        checkBox->setChecked(true);
        visibilityGrid->addWidget(checkBox, row, 0);
        visibilityGrid->addWidget(widgets[row], row, 1);

        // Один и тот же слот Qt получает состояние каждого чекбокса.
        connect(checkBox, &QCheckBox::toggled, widgets[row], &QWidget::setVisible);
    }

    left->setFocus();
}
