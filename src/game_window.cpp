#include "game_window.h"
#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QSignalBlocker>
#include <QVBoxLayout>
#include <array>
#include <cmath>

namespace {
const QColor ink("#263b2e");
const QColor paper("#f3e9cd");
const QColor accent("#b04f29");
constexpr std::array<std::array<double, 2>, PreviewModel::townCount> positions{{
    {.72,.44}, {.88,.48}, {.74,.27}, {.60,.14}, {.40,.14},
    {.43,.44}, {.29,.60}, {.12,.64}, {.12,.80}, {.36,.88},
    {.55,.75}, {.81,.81}, {.77,.65}
}};
// Display-only connections matching World::World() in map.cpp.
// Movement and pathfinding always use the original C++ World model.
constexpr std::array<std::array<int, 2>, 15> roads{{
    {0,1}, {0,2}, {2,3}, {3,4}, {4,5}, {5,0}, {5,6}, {6,7},
    {7,8}, {8,9}, {8,10}, {9,10}, {10,11}, {11,12}, {12,0}
}};

QString townName(int town) {
    return QString::fromStdString(locToString(town)).replace('-', ' ');
}

QLabel* label(const QString& text, const QString& name, QWidget* parent = nullptr) {
    auto* result = new QLabel(text, parent);
    result->setObjectName(name);
    result->setWordWrap(true);
    result->setTextInteractionFlags(Qt::TextSelectableByMouse);
    return result;
}
}

RoadMap::RoadMap(PreviewModel& value, QWidget* parent) : QWidget(parent), model(value) {
    setObjectName("roadMap");
    setAccessibleName("Road map");
    setToolTip("Click a town dot to select your destination.");
    setMinimumSize(480, 350);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

QPointF RoadMap::townPoint(int town) const {
    return {22 + positions[town][0] * (width() - 44),
            10 + positions[town][1] * (height() - 30)};
}

void RoadMap::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), paper);
    painter.setPen(QPen(QColor(155,143,102,45), .8));
    for (int band = 0; band < 20; ++band) {
        QPainterPath contour;
        for (int x = 0; x <= width(); x += 4) {
            double u = static_cast<double>(x) / width();
            double y = height() * (band / 19.0 + .05 * std::sin(u*11+band*.21)
                                  + .025 * std::sin(u*23-band*.11));
            if (x == 0) contour.moveTo(x,y); else contour.lineTo(x,y);
        }
        painter.drawPath(contour);
    }
    painter.setPen(QPen(QColor("#888069"), 1.5));
    for (const auto& edge : roads) painter.drawLine(townPoint(edge[0]), townPoint(edge[1]));
    painter.setPen(QPen(accent, 4, Qt::SolidLine, Qt::RoundCap));
    const auto route = model.route();
    for (std::size_t i = 1; i < route.size(); ++i)
        painter.drawLine(townPoint(route[i-1]), townPoint(route[i]));

    QFont townFont = font();
    townFont.setPointSize(10);
    townFont.setBold(true);
    const QFontMetricsF metrics(townFont);
    for (int town = 0; town < PreviewModel::townCount; ++town) {
        QPointF point = townPoint(town);
        bool here = town == model.position();
        bool selected = town == model.destination() && !here;
        double radius = here || selected ? 7 : 4.5;
        painter.setPen(QPen(here ? ink : selected ? accent : QColor("#858371"), here ? 4 : 2));
        painter.setBrush(QColor("#fff9e7"));
        painter.drawEllipse(point, radius, radius);
        QString text = townName(town);
        bool above = town == 0 || town == 2 || town == 3 || town == 4 || town == 10;
        QPointF baseline(point.x() - metrics.horizontalAdvance(text)/2,
                         point.y() + (above ? -14 : 13 + metrics.ascent()));
        QPainterPath textPath;
        textPath.addText(baseline, townFont, text);
        painter.setPen(QPen(paper, 3.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.setBrush(ink);
        painter.drawPath(textPath);
        painter.fillPath(textPath, ink);
    }
}

void RoadMap::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton) return;
    for (int town = 0; town < PreviewModel::townCount; ++town) {
        auto delta = event->position() - townPoint(town);
        if (std::hypot(delta.x(), delta.y()) <= 16) {
            emit townSelected(town);
            return;
        }
    }
}

GameWindow::GameWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Finding Something to Do — Eastern Washington");
    resize(1120, 700);
    setMinimumSize(900, 600);
    auto* root = new QWidget(this);
    root->setObjectName("root");
    setCentralWidget(root);
    setStyleSheet(R"CSS(
        QWidget#root { background: #f3e9cd; color: #263b2e; }
        QLabel { color: #263b2e; font-size: 14px; }
        QFrame#masthead { background: #263b2e; }
        QFrame#masthead QLabel { color: #fff5de; }
        QLabel#region { color: #e6d3a0; font-size: 12px; font-weight: bold; }
        QLabel#title { font-family: Georgia, serif; font-size: 30px; }
        QLabel#currentTown { font-size: 23px; font-weight: bold; }
        QLabel#section { font-size: 21px; font-weight: bold; }
        QLabel#caption { font-size: 12px; color: #59654f; }
        QLabel#fieldCaption { font-size: 13px; font-weight: bold; }
        QComboBox { color: #263b2e; background: #e4dac1; padding: 7px; border: 1px solid #b8b19b; border-radius: 5px; }
        QComboBox QAbstractItemView { color: #263b2e; background: #fff8e8; selection-color: white; selection-background-color: #2a5040; }
        QPushButton { color: #263b2e; background: #e4dac1; border: 1px solid #b8b19b; border-radius: 5px; padding: 9px 13px; font-size: 14px; }
        QPushButton#travel { color: #fff9e9; background: #2a5040; border-color: #2a5040; }
        QPushButton:hover { border-color: #b04f29; }
        QPushButton:focus, QComboBox:focus { border: 2px solid #b04f29; }
        QPushButton:disabled, QPushButton#travel:disabled { color: #8b8b78; background: #e6dfc9; border-color: #d8d0b9; }
    )CSS");
    auto* layout = new QVBoxLayout(root);
    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(0);
    auto* header = new QFrame(root);
    header->setObjectName("masthead");
    auto* headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(26,18,28,20);
    auto* heading = new QVBoxLayout;
    heading->setSpacing(5);
    heading->addWidget(label("EASTERN WASHINGTON", "region"));
    heading->addWidget(label("Finding Something to Do", "title"));
    headerLayout->addLayout(heading, 1);
    auto* location = new QVBoxLayout;
    location->addWidget(label("CURRENT TOWN", "locationCaption"));
    currentTown = label("", "currentTown");
    location->addWidget(currentTown);
    headerLayout->addLayout(location);
    layout->addWidget(header);

    auto* content = new QHBoxLayout;
    content->setContentsMargins(22,20,26,18);
    content->setSpacing(30);
    auto* mapLayout = new QVBoxLayout;
    mapLayout->addWidget(label("Road map", "section"));
    roadMap = new RoadMap(model, root);
    mapLayout->addWidget(roadMap, 1);
    mapLayout->addWidget(label("Click a town to plan a trip. Green: current town. Orange: selected route.", "caption"));
    content->addLayout(mapLayout, 1);
    auto* controls = new QWidget(root);
    controls->setMinimumWidth(265);
    controls->setMaximumWidth(320);
    auto* controlLayout = new QVBoxLayout(controls);
    controlLayout->setContentsMargins(0,0,0,0);
    controlLayout->setSpacing(12);
    controlLayout->addWidget(label("Plan a trip", "section"));
    controlLayout->addSpacing(12);
    auto* destinationLabel = label("&Destination", "fieldCaption");
    controlLayout->addWidget(destinationLabel);
    destinations = new QComboBox(controls);
    destinations->setObjectName("destinations");
    destinations->setAccessibleName("Destination");
    for (int town = 0; town < PreviewModel::townCount; ++town) destinations->addItem(townName(town));
    destinations->setCurrentIndex(model.destination());
    destinationLabel->setBuddy(destinations);
    controlLayout->addWidget(destinations);
    controlLayout->addSpacing(10);
    controlLayout->addWidget(label("Shortest route", "fieldCaption"));
    plannedRoute = label("", "plannedRoute");
    plannedRoute->setMinimumHeight(75);
    plannedRoute->setAlignment(Qt::AlignTop);
    controlLayout->addWidget(plannedRoute);
    auto* actions = new QHBoxLayout;
    travelButton = new QPushButton("&Travel", controls);
    travelButton->setObjectName("travel");
    backButton = new QPushButton("&Backtrack", controls);
    backButton->setObjectName("backtrack");
    actions->addWidget(travelButton);
    actions->addWidget(backButton);
    controlLayout->addLayout(actions);
    controlLayout->addSpacing(14);
    controlLayout->addWidget(label("Travel history", "section"));
    travelHistory = label("", "travelHistory");
    travelHistory->setMinimumHeight(80);
    travelHistory->setAlignment(Qt::AlignTop);
    controlLayout->addWidget(travelHistory);
    controlLayout->addStretch();
    status = label("Choose a town, then click Travel.", "status");
    status->setMinimumHeight(44);
    controlLayout->addWidget(status);
    content->addWidget(controls);
    layout->addLayout(content, 1);

    connect(destinations, &QComboBox::currentIndexChanged, this, &GameWindow::selectDestination);
    connect(roadMap, &RoadMap::townSelected, this, &GameWindow::selectDestination);
    connect(travelButton, &QPushButton::clicked, this, &GameWindow::travel);
    connect(backButton, &QPushButton::clicked, this, &GameWindow::backtrack);
    refresh();
}

void GameWindow::refresh() {
    currentTown->setText(townName(model.position()));
    const QSignalBlocker blocker(destinations);
    destinations->setCurrentIndex(model.destination());
    QStringList towns;
    for (int town : model.route()) towns << townName(town);
    plannedRoute->setText(model.position() == model.destination()
        ? QString::fromUtf8("You’re already here.") : towns.join(QString::fromUtf8(" → ")));
    travelButton->setEnabled(model.position() != model.destination());
    backButton->setEnabled(!model.history().empty());
    towns.clear();
    const auto& history = model.history();
    for (auto town = history.rbegin(); town != history.rend() && towns.size() < 4; ++town)
        towns << townName(*town);
    travelHistory->setText(towns.isEmpty() ? "No previous towns yet." : towns.join('\n'));
    roadMap->update();
}

void GameWindow::selectDestination(int town) {
    if (!model.selectDestination(town)) return;
    status->clear();
    refresh();
}

void GameWindow::travel() {
    if (model.travel()) status->setText("Arrived in " + townName(model.position()) + ".");
    else status->setText("Could not travel. Please choose another destination.");
    refresh();
}

void GameWindow::backtrack() {
    if (model.backtrack()) status->setText("Backtracked to " + townName(model.position()) + ".");
    else status->setText("No previous town to backtrack to.");
    refresh();
}
