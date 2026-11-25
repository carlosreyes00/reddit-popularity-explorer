//
// Created by Tomas Lopez Devia 11/25/26.
//

#include "Application.h"
#include <QApplication>
#include <QComboBox>
#include <QHBoxLayout>
#include <QPushButton>
#include <QRadioButton>
#include <iostream>
#include <qwidget.h>

Application::Application() {}

int Application::exec(int argc, char** argv) {
    // TODO: cleanup memory
    QApplication app(argc,argv);

    QWidget* window = new QWidget;
    QHBoxLayout* main_layout = new QHBoxLayout(window);

    QWidget* left_pane = new QWidget;
    main_layout->addWidget(left_pane);

    QWidget* right_pane = new QWidget;
    main_layout->addWidget(right_pane);

    QVBoxLayout* right_layout = new QVBoxLayout(left_pane);

    QWidget* sort_options = new QWidget;
    main_layout->addWidget(sort_options);

    QWidget* sort_using_widget = new QWidget;

    QRadioButton* merge_sort_option = new QRadioButton("Merge Sort");
    QRadioButton* heap_sort_option = new QRadioButton("Heap Sort");

    QHBoxLayout* sort_using_layout = new QHBoxLayout(sort_using_widget);
    sort_using_layout->addWidget(merge_sort_option);
    sort_using_layout->addWidget(heap_sort_option);

    QComboBox* sort_by_dropdown = new QComboBox;
    sort_by_dropdown->insertItem(0, "option 1");
    sort_by_dropdown->insertItem(1, "option 2");

    QVBoxLayout* sort_options_layout = new QVBoxLayout(sort_options);
    sort_options_layout->addWidget(sort_using_widget);
    sort_options_layout->addWidget(sort_by_dropdown);

    QWidget* entries = new QWidget;
    main_layout->addWidget(entries);

    window->show();

	return app.exec();
}
