#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_mainwindow.h"
#include "interface/Interface.hpp"
#include "drawer/BaseDrawer.hpp"
#include "drawer/DrawerSolution.hpp"
#include <iostream>

#include <QGraphicsSceneMouseEvent>
#include <QDebug>
#include <QGraphicsEllipseItem>
#include <QGraphicsPathItem>
#include <QPainterPath>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QCheckBox>

class GraphicsInputScene;

class mainwindow : public QMainWindow
{
    Q_OBJECT

public:
    mainwindow(QWidget* parent = nullptr);
    ~mainwindow();

    void showError(QString str);

    void clearGraphInput();
    
    void btnMoveClicked();
    void btnMoveAllClicked();

    void btnRotateClicked();
    void btnRotateAllClicked();

    void btnScaleClicked();
    void btnScaleAllClicked();

    void btnNewCameraClicked();
    void btnDeleteCameraClicked();
    void choosedCamera();

    void btnGraphGenerateClicked();
    void btnEquGenerateClicked();
    void btnLoadModelClicked();
    void btnDeleteModelClicked();
    void btnDeleteAllModelClicked();
    void choosedModel();
    void btnClearStageClicked();

    void set_color();

private:
    Ui::MainWindow ui;
    std::shared_ptr<QGraphicsScene> scene;
    std::shared_ptr<GraphicsInputScene> input_scene;

    std::shared_ptr<Interface> m_interface;
    std::shared_ptr<App> m_app;

    QColor m_color = QColor(255, 255, 255);

    void initUi(QWidget* pWidget);

    //void updateTable();

    void connectAll();

    void btnUndoClicked();

    void createMessage(const std::string& title, const std::string& text);
};

class GraphicsInputScene : public QGraphicsScene//, public std::enable_shared_from_this<GraphicsInputScene>
{
    Q_OBJECT

public:

    explicit GraphicsInputScene(QObject* parent = 0);
    GraphicsInputScene(qreal x, qreal y, qreal width, qreal height, QObject* parent = nullptr);
    GraphicsInputScene(const GraphicsInputScene& scene);

    void addPoint(QPointF p);
    void draw();
    void clear();

    std::vector<QPointF> get_points();

signals:

public slots:
    virtual void mousePressEvent(QGraphicsSceneMouseEvent* e);
    virtual void mouseMoveEvent(QGraphicsSceneMouseEvent* mouseEvent);
private:
    std::vector<QPointF> m_points;
    std::shared_ptr<QImage> m_image;
    int m_sign = 0;
};


class GraphicsScene : public QGraphicsScene
{
    Q_OBJECT

public:

    explicit GraphicsScene(QObject *parent = 0);
    GraphicsScene(qreal x, qreal y, qreal width, qreal height, std::shared_ptr<App> app, std::shared_ptr<Interface> interface, QObject *parent = nullptr);

signals:

public slots:
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *e);
    virtual void mouseMoveEvent(QGraphicsSceneMouseEvent *mouseEvent);
    virtual void wheelEvent(QGraphicsSceneWheelEvent *event);
private:
    QPointF m_start;
    std::shared_ptr<App> m_app;
    std::shared_ptr<Interface> m_interface;
};
