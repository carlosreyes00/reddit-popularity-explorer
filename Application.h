//
// Created by Tomas Lopez Devia on 11/25/26.
//

#pragma once

#ifndef REDDIT_POPULARITY_EXPLORER_APPLICATION_H
    #define REDDIT_POPULARITY_EXPLORER_APPLICATION_H

    #include <QAbstractButton>
    #include <QObject>

class Application : public QObject {
    Q_OBJECT

  public:
    Application();
    int exec(int argc, char** argv);

  public slots:
    void sortCategoryChanged(QString new_category);
    void sortMethodChanged(QAbstractButton* button, bool checked);

  private:
    // sorts with the current settings and displays on gui
    void sortAndDisplay();

    std::string sort_category;
    std::string sort_method;
    std::vector<int> entries;
};

#endif // REDDIT_POPULARITY_EXPLORER_PARSING_H
