//
// Created by Tomas Lopez Devia on 11/25/26.
//

#pragma once

#ifndef REDDIT_POPULARITY_EXPLORER_APPLICATION_H
    #define REDDIT_POPULARITY_EXPLORER_APPLICATION_H

    #include "Benchmark.h"
    #include "Post.h"
    #include "Sorting.h"
    #include <QAbstractButton>
    #include <QLabel>
    #include <QObject>
    #include <QTableWidget>

class Application : public QObject {
    Q_OBJECT

  public:
    Application();
    ~Application();

    int exec(int argc, char** argv);

  public slots:
    void sortCategoryChanged(QString new_category);
    void sortMethodChanged(QAbstractButton* button, bool checked);
    void sortAscendingChanged(Qt::CheckState check_state);
    void selectFileClicked();

  private:
    // sorts with the current settings and displays on gui
    void resizeTable(size_t num_posts);
    void sortAndDisplay();
    void loadPostsFromFile(const QString& file);

    SortField sort_field = SortField::Score;
    SortAlgorithm sort_algorithm = SortAlgorithm::Heap;
    bool sort_ascending = false;
    std::vector<Post> posts;

    QTableWidget* tableWidget = nullptr;
    QWidget* app_widget;
    QLabel* sort_time_widget;
};

#endif // REDDIT_POPULARITY_EXPLORER_PARSING_H
