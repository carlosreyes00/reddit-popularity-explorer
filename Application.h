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

    void setPosts(std::vector<Post>& posts);

    int exec(int argc, char** argv);

  public slots:
    void sortCategoryChanged(QString new_category);
    void sortMethodChanged(QAbstractButton* button, bool checked);
    void sortAscendingChanged(Qt::CheckState check_state);

  private:
    // sorts with the current settings and displays on gui
    void sortAndDisplay();

    SortField sort_field = SortField::Score;
    SortAlgorithm sort_algorithm = SortAlgorithm::Heap;
    bool sort_ascending = false;
    std::vector<Post> posts;

    QTableWidget* tableWidget = nullptr;
    QWidget* app_widget;
    QLabel* sort_time_widget;
};

#endif // REDDIT_POPULARITY_EXPLORER_PARSING_H
