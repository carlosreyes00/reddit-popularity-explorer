//
// Created by Tomas Lopez Devia 11/25/26.
//

#include "Application.h"
#include "Benchmark.h"
#include "Sorting.h"
#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QPushButton>
#include <QRadioButton>
#include <QTableWidget>
#include <QWidget>
#include <iostream>

SortField stringToSortField(std::string str) {
    if (str == "Score") return SortField::Score;
    if (str == "Comments") return SortField::Comments;
    if (str == "Date") return SortField::Date;
    return SortField::Date;
}

std::string sortFieldToString(SortField field) {
    if (field == SortField::Score) return "Score";
    if (field == SortField::Comments) return "Comments";
    if (field == SortField::Date) return "Date";
    return "Date";
}

std::vector<SortField> ListOfSortFields() {
    return {
        SortField::Score,
        SortField::Comments,
        SortField::Date,
    };
}

std::vector<std::string> ListOfPostFields() {
    return {
        "Title",          "Score", "Subreddit", "Reddit Id", "numberOfComments",
        "Unix Timestamp",
        // "Image Id",
    };
}

SortAlgorithm stringToSortAlgorithm(std::string str) {
    if (str == "Heap Sort") return SortAlgorithm::Heap;
    if (str == "Merge Sort") return SortAlgorithm::Merge;
    return SortAlgorithm::Merge;
}

std::string sortAlgorithmToString(SortAlgorithm algorithm) {
    if (algorithm == SortAlgorithm::Heap) return "Heap Sort";
    if (algorithm == SortAlgorithm::Merge) return "Merge Sort";
    return "Merge Sort";
}

Application::Application() {}

int Application::exec(int argc, char** argv) {
    // TODO: cleanup memory
    QApplication app(argc, argv);

    std::vector<SortField> sort_fields = ListOfSortFields();

    QWidget* window = new QWidget;
    QHBoxLayout* main_layout = new QHBoxLayout(window);

    // TODO: left_pane
    QWidget* left_pane = new QWidget(window);
    main_layout->addWidget(left_pane);

    QWidget* right_pane = new QWidget(window);

    // Sort option widgets:
    QWidget* sort_options = new QWidget(right_pane);

    // Sort method radio buttons
    QWidget* sort_method_widget = new QWidget(sort_options);
    QRadioButton* merge_sort_option =
      new QRadioButton("Merge Sort", sort_method_widget);
    QRadioButton* heap_sort_option =
      new QRadioButton("Heap Sort", sort_method_widget);

    QButtonGroup* button_group = new QButtonGroup(sort_options);
    button_group->addButton(merge_sort_option);
    button_group->addButton(heap_sort_option);

    // initialize with merge sort
    merge_sort_option->toggle();

    QObject::connect(button_group,
                     &QButtonGroup::buttonToggled,
                     this,
                     &Application::sortMethodChanged);

    QHBoxLayout* sort_method_layout = new QHBoxLayout(sort_method_widget);
    sort_method_layout->addWidget(merge_sort_option);
    sort_method_layout->addWidget(heap_sort_option);

    // Sort category dropdown
    QComboBox* sort_category_dropdown = new QComboBox(sort_options);

    // insert all categories into dropdown
    for (int i = 0; i < sort_fields.size(); i++) {
        sort_category_dropdown->insertItem(
          i,
          QString::fromStdString(sortFieldToString(sort_fields[i])));
    }

    // initialize with first option
    sort_category_dropdown->setCurrentIndex(0);

    QObject::connect(sort_category_dropdown,
                     &QComboBox::currentTextChanged,
                     this,
                     &Application::sortCategoryChanged);

    QCheckBox* sort_ascending_checkbox =
      new QCheckBox("Ascending", sort_options);

    sort_ascending_checkbox->setChecked(false);

    QObject::connect(sort_ascending_checkbox,
                     &QCheckBox::checkStateChanged,
                     this,
                     &Application::sortAscendingChanged);

    QVBoxLayout* sort_options_layout = new QVBoxLayout(sort_options);
    sort_options_layout->addWidget(sort_method_widget);
    sort_options_layout->addWidget(sort_category_dropdown);
    sort_options_layout->addWidget(sort_ascending_checkbox);

    QWidget* entries = new QWidget;

    // initializes table with data
    std::vector<std::string> all_post_fields = ListOfPostFields();

    tableWidget =
      new QTableWidget(posts.size(), all_post_fields.size(), entries);

    // set headers
    for (int i = 0; i < all_post_fields.size(); i++) {
        QTableWidgetItem* curr_header =
          new QTableWidgetItem(QString::fromStdString(all_post_fields[i]));
        tableWidget->setHorizontalHeaderItem(i, curr_header);
    }

    // initialize all empty items
    for (int row = 0; row < tableWidget->rowCount(); row++) {
        for (int col = 0; col < tableWidget->columnCount(); col++) {
            QTableWidgetItem* curr_item = new QTableWidgetItem("");
            tableWidget->setItem(row, col, curr_item);
        }
    }

    // populate items with data from posts
    sortAndDisplay();

    QVBoxLayout* right_layout = new QVBoxLayout(right_pane);
    right_layout->addWidget(sort_options);
    right_layout->addWidget(entries);

    main_layout->addWidget(right_pane);

    window->show();

    return app.exec();
}

void Application::sortCategoryChanged(QString new_category) {
    sort_field = stringToSortField(new_category.toStdString());

    // must re-sort and display new results
    sortAndDisplay();
}

void Application::sortMethodChanged(QAbstractButton* button, bool checked) {
    if (checked) {
        std::string button_text = button->text().toStdString();
        sort_algorithm = stringToSortAlgorithm(button_text);
    }

    // must re-sort and display new results
    sortAndDisplay();
}

void Application::sortAndDisplay() {
    // TODO: display sort time
    double sort_time =
      sortAndMeasure(posts, sort_algorithm, sort_field, sort_ascending);

    // populate contents
    for (int i = 0; i < posts.size(); i++) {
        Post& currPost = posts[i];

        tableWidget->item(i, 0)->setText(
          QString::fromStdString(currPost.title));
        tableWidget->item(i, 1)->setText(QString::number(currPost.score));
        tableWidget->item(i, 2)->setText(
          QString::fromStdString(currPost.subreddit));
        tableWidget->item(i, 3)->setText(
          QString::fromStdString(currPost.redditId));
        tableWidget->item(i, 4)->setText(
          QString::number(currPost.numberOfComments));
        tableWidget->item(i, 5)->setText(QString::number(currPost.timestamp));
    }
}

void Application::setPosts(std::vector<Post>& posts) {
    this->posts = posts;
}

void Application::sortAscendingChanged(Qt::CheckState check_state) {
    sort_ascending = check_state == Qt::Checked;

    // must re-sort and display new results
    sortAndDisplay();
}
