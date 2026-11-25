//
// Created by Tomas Lopez Devia 11/25/26.
//

#include "Application.h"
#include <QApplication>
#include <QButtonGroup>
#include <QComboBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QPushButton>
#include <QRadioButton>
#include <QTableWidget>
#include <QWidget>
#include <iostream>

Application::Application() {}

int Application::exec(int argc, char** argv) {
    // TODO: cleanup memory
    QApplication app(argc, argv);

    // TODO: determine at runtime
    int num_entries = 10;
    int num_categories = 10;

    QWidget* window = new QWidget;
    QHBoxLayout* main_layout = new QHBoxLayout(window);

    // TODO: left_pane
    QWidget* left_pane = new QWidget;
    main_layout->addWidget(left_pane);

    QWidget* right_pane = new QWidget;

    // Sort option widgets:
    QWidget* sort_options = new QWidget;

    // Sort method radio buttons
    QWidget* sort_method_widget = new QWidget;
    QRadioButton* merge_sort_option = new QRadioButton("Merge Sort");
    QRadioButton* heap_sort_option = new QRadioButton("Heap Sort");

    QButtonGroup* button_group = new QButtonGroup;
    button_group->addButton(merge_sort_option);
    button_group->addButton(heap_sort_option);

    QObject::connect(button_group,
                     &QButtonGroup::buttonToggled,
                     this,
                     &Application::sortMethodChanged);

    QHBoxLayout* sort_method_layout = new QHBoxLayout(sort_method_widget);
    sort_method_layout->addWidget(merge_sort_option);
    sort_method_layout->addWidget(heap_sort_option);

    // Sort category dropdown
    QComboBox* sort_category_dropdown = new QComboBox;
    sort_category_dropdown->insertItem(0, "option 1");
    sort_category_dropdown->insertItem(1, "option 2");

    QObject::connect(sort_category_dropdown,
                     &QComboBox::currentTextChanged,
                     this,
                     &Application::sortCategoryChanged);

    QVBoxLayout* sort_options_layout = new QVBoxLayout(sort_options);
    sort_options_layout->addWidget(sort_method_widget);
    sort_options_layout->addWidget(sort_category_dropdown);

    QWidget* entries = new QWidget;

    QTableWidget* tableWidget =
      new QTableWidget(num_entries, num_categories, entries);

    QTableWidgetItem* header_item1 = new QTableWidgetItem("category1");
    tableWidget->setHorizontalHeaderItem(0, header_item1);

    QTableWidgetItem* new_item = new QTableWidgetItem("item1");
    tableWidget->setItem(1, 1, new_item);

    QVBoxLayout* right_layout = new QVBoxLayout(left_pane);
    right_layout->addWidget(sort_options);
    right_layout->addWidget(entries);

    main_layout->addWidget(right_pane);

    window->show();

    return app.exec();
}

void Application::sortCategoryChanged(QString new_category) {
    sort_category = new_category.toStdString();

    // must re-sort and display new results
    sortAndDisplay();
}

void Application::sortMethodChanged(QAbstractButton* button, bool checked) {
    if (checked) {
        std::string button_text = button->text().toStdString();
        sort_method = button_text;
    }

    // must re-sort and display new results
    sortAndDisplay();
}

void Application::sortAndDisplay() {
    // TODO: implement
}
