//
// Created by Tomas Lopez Devia 11/25/26.
//

#include "Application.h"
#include "Benchmark.h"
#include "Parsing.h"
#include "Sorting.h"
#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QScreen>
#include <QTableWidget>
#include <QWidget>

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
        "Title",
        "Score",
        "Subreddit",
        "Reddit Id",
        "Number Of Comments",
        "Unix Timestamp",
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

Application::~Application() {
    // deleting parent deletes all children as well
    delete app_widget;
}

int Application::exec(int argc, char** argv) {
    QApplication app(argc, argv);

    std::vector<SortField> sort_fields = ListOfSortFields();

    // for now, have the right pane be the main app widget
    app_widget = new QWidget;

    app_widget->setFixedSize(1600, 800);

    // Sort option widgets
    QGroupBox* sort_options = new QGroupBox("Sort Options");

    // Sort method radio buttons
    QWidget* sort_method_widget = new QGroupBox("Merge Algorithm:");
    QRadioButton* merge_sort_option = new QRadioButton("Merge Sort");
    QRadioButton* heap_sort_option = new QRadioButton("Heap Sort");

    // must parent so it gets cleaned up on destructor
    QButtonGroup* button_group = new QButtonGroup(sort_method_widget);
    button_group->addButton(merge_sort_option);
    button_group->addButton(heap_sort_option);

    // initialize with merge sort
    merge_sort_option->toggle();

    QObject::connect(button_group,
                     &QButtonGroup::buttonToggled,
                     this,
                     &Application::sortMethodChanged);

    QVBoxLayout* sort_method_layout = new QVBoxLayout(sort_method_widget);
    sort_method_layout->addWidget(merge_sort_option);
    sort_method_layout->addWidget(heap_sort_option);

    // Sort category dropdown
    QComboBox* sort_category_dropdown = new QComboBox;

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

    QCheckBox* sort_ascending_checkbox = new QCheckBox;

    sort_ascending_checkbox->setChecked(false);

    QObject::connect(sort_ascending_checkbox,
                     &QCheckBox::checkStateChanged,
                     this,
                     &Application::sortAscendingChanged);

    sort_time_widget = new QLabel;

    QPushButton* file_select_button = new QPushButton("Select File");

    QObject::connect(file_select_button,
                     &QPushButton::clicked,
                     this,
                     &Application::selectFileClicked);

    QWidget* form_widget = new QWidget;
    QFormLayout* form_layout = new QFormLayout(form_widget);
    form_layout->addRow("Category:", sort_category_dropdown);
    form_layout->addRow("Ascending:", sort_ascending_checkbox);
    form_layout->addRow("Sort Time (ms):", sort_time_widget);
    form_layout->addRow(file_select_button);

    QHBoxLayout* sort_options_layout = new QHBoxLayout(sort_options);
    sort_options_layout->addWidget(sort_method_widget);
    sort_options_layout->addWidget(form_widget);

    // initializes table with data
    std::vector<std::string> all_post_fields = ListOfPostFields();

    // initialize with 1 empty entry
    tableWidget = new QTableWidget(1, all_post_fields.size());

    // set headers
    for (int i = 0; i < tableWidget->columnCount(); i++) {
        QTableWidgetItem* curr_header =
          new QTableWidgetItem(QString::fromStdString(all_post_fields[i]));
        tableWidget->setHorizontalHeaderItem(i, curr_header);
    }

    // set sizing rules for table
    QHeaderView* table_header = tableWidget->horizontalHeader();
    table_header->setMinimumSectionSize(100);
    table_header->setSectionResizeMode(QHeaderView::Stretch);
    table_header->setSectionResizeMode(0, QHeaderView::Interactive);
    table_header->resizeSection(0, 800);

    // initialize all empty items
    // for (int row = 0; row < tableWidget->rowCount(); row++) {
    //     for (int col = 0; col < tableWidget->columnCount(); col++) {
    //         QTableWidgetItem* curr_item = new QTableWidgetItem("");
    //         tableWidget->setItem(row, col, curr_item);
    //     }
    // }

    QVBoxLayout* main_layout = new QVBoxLayout(app_widget);
    main_layout->addWidget(sort_options);
    main_layout->addWidget(tableWidget);

    app_widget->show();

    return app.exec();
}

void Application::resizeTable(size_t num_posts) {
    // automatically removes any extra items
    tableWidget->setRowCount(num_posts);

    // add any extra entries if neccesary
    for (int row = 0; row < tableWidget->rowCount(); row++) {
        for (int col = 0; col < tableWidget->columnCount(); col++) {
            QTableWidgetItem* curr_item = tableWidget->item(row, col);
            // only set item if none exists here
            if (!curr_item) {
                curr_item = new QTableWidgetItem("");
                tableWidget->setItem(row, col, curr_item);
            }
        }
    }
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
    double sort_time =
      sortAndMeasure(posts, sort_algorithm, sort_field, sort_ascending);
    sort_time_widget->setText(QString::number(sort_time));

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

void Application::sortAscendingChanged(Qt::CheckState check_state) {
    sort_ascending = check_state == Qt::Checked;

    // must re-sort and display new results
    sortAndDisplay();
}

void Application::selectFileClicked() {
    auto fileName = QFileDialog::getOpenFileName(app_widget,
                                                 tr("Open Posts"),
                                                 QString(),
                                                 tr("CSV Files (*.csv)"));
    loadPostsFromFile(fileName);
}

void Application::loadPostsFromFile(const QString& file) {
    this->posts = parseSubmissions(file.toStdString());
    // must remake table since number of entries might change
    resizeTable(posts.size());

    // populate with post data
    sortAndDisplay();
}
