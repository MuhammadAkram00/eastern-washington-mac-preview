#pragma once

#include "preview_model.h"
#include <QMainWindow>

class QComboBox;
class QLabel;
class QPushButton;

class RoadMap : public QWidget {
    Q_OBJECT
public:
    explicit RoadMap(PreviewModel& model, QWidget* parent = nullptr);
signals:
    void townSelected(int town);
protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent* event) override;
private:
    QPointF townPoint(int town) const;
    PreviewModel& model;
};

class GameWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit GameWindow(QWidget* parent = nullptr);
private:
    void refresh();
    void selectDestination(int town);
    void travel();
    void backtrack();

    PreviewModel model;
    RoadMap* roadMap;
    QComboBox* destinations;
    QLabel* currentTown;
    QLabel* plannedRoute;
    QLabel* travelHistory;
    QLabel* status;
    QPushButton* travelButton;
    QPushButton* backButton;
};
