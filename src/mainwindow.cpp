#include <QFileDialog>
#include <QMessageBox>
#include "objects/MeshObject/MeshObject.hpp"
#include "mainwindow.h"
#include "exceptions.hpp"
#include "managers/ManagerSolution.hpp"
#include "animation/AnimationManager.hpp"
#include <qtimer.h>
#include <QDoubleValidator>
#include <QIntValidator>
#include <QColorDialog>
#include "load/ObjectCreatorSolution.hpp"

std::string eval_python(QString equ, double y) {
    //std::string tmp = equ.replace("y", QString("(") + QString::fromStdString(std::to_string(y)) + QString(")")).toStdString();
    std::string command = "py -c \"print(eval('" + equ.toStdString() + "', {'y': " + std::to_string(y) + "}))\"";

    std::string result;
    try
    {
        FILE* pipe = _popen(command.c_str(), "r");
        if (!pipe) {
            throw std::runtime_error("python err");
        }

        char buffer[128];
        while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
            result += buffer;
        }

        _pclose(pipe);
    }
    catch (...)
    {
        result.clear();
    }
    //std::cout << expression << std::endl;
    //std::cout << "size: " << result.size() << ".";
    return result;
}

float get_curve_coord(QString equ, float y) {
    std::string tmp = equ.replace("y", QString("(") + QString::fromStdString(std::to_string(y)) + QString(")")).toStdString();
    //float ret = eval_python(std::format("eval('{}')", tmp));
    
    return 1;
}

//float get_curve_coord(float x)
//{
//    return x * x / 10;
//}

mainwindow::mainwindow(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    connectAll();
    initUi(parent);
}

GraphicsInputScene::GraphicsInputScene(qreal x, qreal y, qreal width, qreal height, QObject* parent) :
    QGraphicsScene(x, y, width, height, parent) 
{
    m_image = std::shared_ptr<QImage>(new QImage(this->width(), this->height(), QImage::Format_RGB32));
    m_image->fill(QColor(255, 255, 255));
    QPixmap item(QPixmap::fromImage(*m_image));
    this->addPixmap(item);
    this->addLine(QLine(this->width() / 2, 0, this->width() / 2, this->height()), QPen({ 0, 0, 0 }));
}

GraphicsInputScene::GraphicsInputScene(QObject* parent) :
    QGraphicsScene(parent) 
{
    m_image = std::shared_ptr<QImage>(new QImage(this->width(), this->height(), QImage::Format_RGB32));
    m_image->fill(QColor(255, 255, 255));
    QPixmap item(QPixmap::fromImage(*m_image));
    this->addPixmap(item);
    this->addLine(QLine(this->width() / 2, 0, this->width() / 2, this->height()), QPen({ 0, 0, 0 }));
}

GraphicsInputScene::GraphicsInputScene(const GraphicsInputScene& scene) : 
    QGraphicsScene(scene.sceneRect().x(), scene.sceneRect().y(), scene.width(), scene.height(), nullptr)
{
    m_image = std::shared_ptr<QImage>(new QImage(this->width(), this->height(), QImage::Format_RGB32));
    m_image->fill(QColor(255, 255, 255));
    QPixmap item(QPixmap::fromImage(*m_image));
    this->addPixmap(item);
    this->addLine(QLine(this->width() / 2, 0, this->width() / 2, this->height()), QPen({ 0, 0, 0 }));
}

void GraphicsInputScene::draw()
{
    QPixmap item(QPixmap::fromImage(*m_image));
    this->addPixmap(item);
    this->addLine(QLine(this->width() / 2, 0, this->width() / 2, this->height()), QPen({ 0, 0, 0 }));
    for (const auto p : m_points)
        this->addEllipse(p.x(), p.y(), 1, 1, QColor(0, 0, 0));
    for (size_t i = 0; m_points.size() > 0 && i < m_points.size() - 1; i++)
        this->addLine(QLine(m_points[i].x(), m_points[i].y(), m_points[i + 1].x(), m_points[i + 1].y()), QPen({0, 0, 0}));
}

void GraphicsInputScene::addPoint(QPointF p)
{
    if (m_points.size() > 0)
        if (m_sign == 0 && (m_points[m_points.size() - 1].y() - p.y()) < 0)
            m_sign = -1;
        else if (m_sign == 0 && (m_points[m_points.size() - 1].y() - p.y()) > 0)
            m_sign = 1;
        else if (m_sign == -1 && (m_points[m_points.size() - 1].y() - p.y()) > 0)
            return;
        else if (m_sign == 1 && (m_points[m_points.size() - 1].y() - p.y()) < 0)
            return;
    /*if (m_points.size() > 1 && (m_points[m_points.size() - 2].y() - m_points[m_points.size() - 1].y())
        * (m_points[m_points.size() - 1].y() - p.y()) < 0)
    {
        printf("error\n");
        return;
    }*/
    /*else if (m_points.size() > 0)
        m_window->getDrawer()->addLine({ (float)m_points[m_points.size() - 1].x(), (float)m_points[m_points.size() - 1].y(), 0 }, { (float) p.x(), (float) p.y(), 0 }, { 0, 0, 0 });
    m_window->getDrawer()->addPoint({ (float) p.x(), (float) p.y(), 0 }, { 0, 0, 0 });*/
    m_points.push_back(p);
    draw();
}

void GraphicsInputScene::clear()
{
    //std::cout << m_points.size() << std::endl;
    m_points.clear();
    std::cout << m_points.size() << std::endl;
    m_sign = 0;
    //this->clear();
    m_image->fill(QColor(255, 255, 255));
    this->addLine(QLine(this->width() / 2, 0, this->width() / 2, this->height()), QPen({0, 0, 0}));
    draw();
}

std::vector<QPointF> GraphicsInputScene::get_points()
{
    if (m_sign == 1)
        std::reverse(std::begin(m_points), std::end(m_points));
    return m_points;
}

void GraphicsInputScene::mousePressEvent(QGraphicsSceneMouseEvent* e)
{
    std::cout << "mouse press event\n";
    addPoint(e->scenePos());
    QGraphicsScene::mousePressEvent(e);
}

void GraphicsInputScene::mouseMoveEvent(QGraphicsSceneMouseEvent* e)
{
    addPoint(e->scenePos());
    QGraphicsScene::mouseMoveEvent(e);
}

GraphicsScene::GraphicsScene(QObject *parent) :
    QGraphicsScene(parent)
{
    this->setBackgroundBrush(Qt::gray);
}

GraphicsScene::GraphicsScene(qreal x, qreal y, qreal width, qreal height, std::shared_ptr<App> app, std::shared_ptr<Interface> m_interface, QObject *parent) :
    QGraphicsScene(x, y, width, height, parent), m_app(app), m_interface(m_interface) {}


void GraphicsScene::mousePressEvent(QGraphicsSceneMouseEvent *e)
{
    m_start = e->scenePos();
    QGraphicsScene::mousePressEvent(e);
}

void GraphicsScene::mouseMoveEvent(QGraphicsSceneMouseEvent *e)
{
    auto delta = (e->scenePos() - m_start);
    m_start = e->scenePos();
    // m_interface->moveCamera(m_app->getActiveScene()->m_scene->getActiveCamera()->getId(), Vector3d(delta.x() / 10, delta.y() / 10, 0));
    m_interface->rotateAllObject(Vector3d(delta.y() / 10, -delta.x() / 10, 0));
    QGraphicsScene::mouseMoveEvent(e);
}

void GraphicsScene::wheelEvent(QGraphicsSceneWheelEvent *event)
{
    QGraphicsScene::wheelEvent(event);
}

AnimationManagerPtr mgr;

void mainwindow::initUi(QWidget *parent) {
    
    m_app = ManagerSolution::getAppManager()->getApp();
    m_interface = std::make_shared<Interface>(m_app);
    scene = std::make_shared<GraphicsScene>(0, 0, 645, 645, m_app, m_interface, parent);
    scene->addRect(scene->sceneRect());
    ui.graphicsView->setScene(scene.get());
    input_scene = std::make_shared<GraphicsInputScene>(0, 0, 463, 239, parent);
    input_scene->addRect(input_scene->sceneRect());
    ui.input_curve->setScene(input_scene.get());
    //ui.input_curve->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    //colorDialog->setWindowFlags(Qt::SubWindow);
    /* a few options that we must set for it to work nicely */
    //colorDialog->setOptions(
    //    QColorDialog::NoButtons
    //);
    //auto path = QString("D:\\bmstu\\cg_nastya\\cg_nastya\\data/scene_light_test_dev2 - Copy - Copy.yaml");
    auto path = QString("D:/bmstu/cg_nastya/cg_nastya/data/empty_scene.yaml");
    if (path.isNull())
    {
        createMessage("Error", "No file");
        return;
    }

    int objectId = -1;
    try
    {
        objectId = m_interface->loadScene(path.toStdString());
        std::shared_ptr<BaseDrawer> drawer = DrawerSolution::create<QtFactory>(scene);
        m_app->getActiveScene()->m_scene->setDrawer(drawer);
        m_interface->newCamera();
        m_app->getActiveScene()->m_scene->draw();
        mgr = m_app->getActiveScene()->m_scene->getAnimationManager();
        //updateTable();
        QTimer* timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, []() {mgr->animateAll(); });
        timer->start(1000 / 60);

    }
    catch (const std::exception& error)
    {
        createMessage("Error", error.what());
        return;
    }
    auto fileName = QFileInfo(path.toUtf8().data()).fileName();
    //ui.comboBox_2->addItem(fileName, objectId);
    //ui.comboBox_2->setCurrentIndex(ui.comboBox_2->count() - 1);

}

enum class eObjectsCols
{
    id = 0,
    name,
    is_visible,
    _count
};

void mainwindow::set_color()
{
    QColorDialog* colorDialog = new QColorDialog(this);
    QColor newColor = colorDialog->getColor();
    if (newColor.isValid())
        m_color = newColor;
}

//void mainwindow::updateTable()
//{
//    const auto &objects = m_app->getActiveScene()->m_scene->getObjects();
//    ui.lst_objects->setColumnCount(static_cast<int>(eObjectsCols::_count));
//    ui.lst_objects->setHorizontalHeaderLabels({ "id", "name", "visibility" });
//    for (const auto &obj : objects)
//    {
//        int row = ui.lst_objects->rowCount();
//        ui.lst_objects->insertRow(row);
//        for (size_t col = 0; col < static_cast<int>(eObjectsCols::_count); col++)
//        {
//            switch (static_cast<eObjectsCols>(col))
//            {
//            case eObjectsCols::id:
//            {
//                ui.lst_objects->setItem(row, col, new QTableWidgetItem(QString::number(obj->m_props.m_id)));
//                break;
//            }
//            case eObjectsCols::is_visible:
//            {
//                QCheckBox *chk = new QCheckBox();
//                chk->setChecked(obj->m_props.m_is_visible);
//                connect(chk, &QCheckBox::stateChanged, this, [this, obj, chk]() {
//                    obj->m_props.m_is_visible = chk->checkState();
//                    }
//                );
//
//                ui.lst_objects->setCellWidget(row, col, chk);
//                break;
//            }
//            case eObjectsCols::name:
//            {
//                ui.lst_objects->setItem(row, col, new QTableWidgetItem(QString::fromStdString(obj->m_props.m_name)));
//                break;
//            }
//            }
//        }
//    }
//    connect(ui.btn_show_all, &QPushButton::pressed, this, [this, objects]() {
//        for (const auto &obj : objects)
//            obj->m_props.m_is_visible = true;
//        }
//    );
//    connect(ui.btn_hide_all, &QPushButton::pressed, this, [this, objects]() {
//        for (const auto &obj : objects)
//            obj->m_props.m_is_visible = false;
//        }
//    );
//}

void mainwindow::connectAll() 
{
    /*connect(ui.button_cam_lup, &QPushButton::pressed, this, [this]() {m_interface->moveCamera(m_app->getActiveScene()->m_scene->getActiveCamera()->getId(), Vector3d(-10, -10, 0)); });
    connect(ui.button_cam_up, &QPushButton::pressed, this, [this]() {m_interface->moveCamera(m_app->getActiveScene()->m_scene->getActiveCamera()->getId(), Vector3d(0, -10, 10)); });
    connect(ui.button_cam_rup, &QPushButton::pressed, this, [this]() {m_interface->moveCamera(m_app->getActiveScene()->m_scene->getActiveCamera()->getId(), Vector3d(10, -10, 0)); });
    connect(ui.button_cam_right, &QPushButton::pressed, this, [this]() {m_interface->moveCamera(m_app->getActiveScene()->m_scene->getActiveCamera()->getId(), Vector3d(10, 0, 0)); });
    connect(ui.button_cam_rdown, &QPushButton::pressed, this, [this]() {m_interface->moveCamera(m_app->getActiveScene()->m_scene->getActiveCamera()->getId(), Vector3d(10, 10, 0)); });
    connect(ui.button_cam_down, &QPushButton::pressed, this, [this]() {m_interface->moveCamera(m_app->getActiveScene()->m_scene->getActiveCamera()->getId(), Vector3d(0, 10, 0)); });
    connect(ui.button_cam_ldown, &QPushButton::pressed, this, [this]() {m_interface->moveCamera(m_app->getActiveScene()->m_scene->getActiveCamera()->getId(), Vector3d(-10, 10, 0)); });
    connect(ui.button_cam_left, &QPushButton::pressed, this, [this]() {m_interface->moveCamera(m_app->getActiveScene()->m_scene->getActiveCamera()->getId(), Vector3d(-10, 0, 0)); });*/
    //connect(ui.button_cam_add, &QPushButton::pressed, this, &mainwindow::btnNewCameraClicked);
    //connect(ui.button_cam_remove, &QPushButton::pressed, this, &mainwindow::btnDeleteCameraClicked);
    
    connect(ui.btn_input_graph, &QPushButton::pressed, this, &mainwindow::btnGraphGenerateClicked);
    connect(ui.btn_input_equ, &QPushButton::pressed, this, &mainwindow::btnEquGenerateClicked);
    connect(ui.btn_clear_scene, &QPushButton::pressed, this, &mainwindow::btnClearStageClicked);
    connect(ui.btn_clear, &QPushButton::pressed, this, &mainwindow::clearGraphInput);
    connect(ui.btn_set_color, &QPushButton::pressed, this, &mainwindow::set_color);

    //connect(ui.pushButton_12, &QPushButton::pressed, this, &mainwindow::btnLoadModelClicked);
    //connect(ui.pushButton_13, &QPushButton::clicked, this, &mainwindow::btnDeleteModelClicked);
    //connect(ui.pushButton_14, &QPushButton::clicked, this, &mainwindow::btnDeleteAllModelClicked);

    ui.input_a->setValidator(new QDoubleValidator());
    ui.input_b->setValidator(new QDoubleValidator());
    ui.input_h->setValidator(new QDoubleValidator());
    ui.input_x->setValidator(new QDoubleValidator());
    ui.input_y->setValidator(new QDoubleValidator());
    ui.input_z->setValidator(new QDoubleValidator());
    ui.input_rot_cnt->setValidator(new QIntValidator());

    connect(ui.shadow_checkBox, &QCheckBox::toggled, this, [&](bool state) {m_app->getActiveScene()->m_scene->set_is_shadows_enabled(state); });
    
    //connect(ui.combo_cameras, &QComboBox::currentIndexChanged, this, &mainwindow::choosedCamera);
    //connect(ui.comboBox_2, &QComboBox::currentIndexChanged, this, &mainwindow::choosedModel);
    // connect(ui.button_undo, &QPushButton::clicked, this, &mainwindow::btnUndoClicked);
}

mainwindow::~mainwindow()
{}

//void mainwindow::btnNewCameraClicked() {
//    int cameraId = m_interface->newCamera();
//
//    QString cameraName = QString("Camera ") + QString::number(cameraId);
//
//    ui.combo_cameras->addItem(cameraName, cameraId);
//    ui.combo_cameras->setCurrentIndex(ui.combo_cameras->count() - 1);
//}

//void mainwindow::choosedModel() {
//    int objectId = ui.comboBox_2->currentData().toInt();
//    m_interface->setScene(objectId);
//}

//void mainwindow::btnDeleteCameraClicked() {
//    if (ui.combo_cameras->count() == 1)
//    {
//        createMessage("Error", "Cant delete the last camera");
//        return;
//    }
//
//    m_interface->deleteCamera(ui.combo_cameras->currentData().toInt());
//    ui.combo_cameras->removeItem(ui.combo_cameras->currentIndex());
//    m_interface->setActiveCamera(ui.combo_cameras->currentData().toInt());
//    m_interface->draw();
//}

//void mainwindow::choosedCamera() {
//    int cameraId = 0;
//    cameraId = ui.combo_cameras->currentData().toInt();
//
//    try
//    {
//        m_interface->setActiveCamera(cameraId);
//    }
//    catch (const std::exception &error)
//    {
//        createMessage("Error", error.what());
//        return;
//    }
//}

void mainwindow::clearGraphInput()
{
    input_scene->clear();
}

void mainwindow::btnGraphGenerateClicked()
{
    std::vector<QPointF> points = this->input_scene->get_points();//{ {1, 1, 0}, {50, 50, 0}, {100, 150, 0} };
    Vector3d position = { ui.input_x->text().replace(",", ".").toFloat(), ui.input_y->text().replace(",", ".").toFloat(), ui.input_z->text().replace(",", ".").toFloat() };
    Vector3d scale = { 1, 1, 1 };
    Vector3d rotation = { 0, 0, 0 };
    GenCurve curve;
    for (const auto vertex : points)
        curve.push_back(Vertex(vertex.x() - this->input_scene->width() / 2, vertex.y(), 0));
    std::cout << qRed(m_color.rgb()) << qGreen(m_color.rgb()) << qBlue(m_color.rgb());
    Scene::ObjectMeta::ObjectProps props("obj", true, Transformation::getResultMatrix(position, scale, rotation));
    const std::shared_ptr<BaseObject> model = std::make_shared<MeshObject>(curve, Color(qRed(m_color.rgb()), qGreen(m_color.rgb()), qBlue(m_color.rgb())), ui.input_rot_cnt->text().toInt());
    m_app->getActiveScene()->m_scene->addObject(std::make_shared<Scene::ObjectMeta>(props, model, nullptr));
    clearGraphInput();
}

void mainwindow::btnEquGenerateClicked()
{
    double a, b, step;
    if (ui.input_func->text().size() == 0 || ui.input_a->text().size() == 0 || ui.input_b->text().size() == 0 || ui.input_h->text().size() == 0)
    {
        createMessage("Error", "Empty values");
        return;
    }
    a = ui.input_a->text().replace(",", ".").toDouble();
    b = ui.input_b->text().replace(",", ".").toDouble();
    step = ui.input_h->text().replace(",", ".").toDouble();
    if (a >= b)
    {
        createMessage("Error", "Invalid boundaries' values");
        return;
    }
    GenCurve curve;
    std::string x = eval_python(ui.input_func->text(), a);
    if (x.size() != 0 && x.find("j") == std::string::npos)
    {
        std::cout << std::endl << x << " " << x.size() << std::endl;
        curve.push_back(Vertex(std::stod(x), -a, 0));
    }
    double y = a + step;
    std::cout << step << std::endl;
    while (y <= b)
    {
        x = eval_python(ui.input_func->text(), y);
        if (x.size() != 0 && x.find("j") == std::string::npos)
        {
            std::cout << std::endl << x << " " << x.size() << std::endl;
            curve.push_back(Vertex(std::stod(x), -y, 0));
        }
        y += step;
        //std::cout << y << std::endl;
    }
    x = eval_python(ui.input_func->text(), b);
    if (x.size() != 0 && x.find("j") == std::string::npos)
    {
        std::cout << std::endl << x << " " << x.size() << std::endl;
        curve.push_back(Vertex(std::stod(x), -b, 0));
    }
    std::cout << ui.input_x->text().replace(",", ".").toFloat() << ui.input_y->text().replace(",", ".").toFloat() << ui.input_z->text().replace(",", ".").toFloat();
    Vector3d position = { ui.input_x->text().replace(",", ".").toFloat(), ui.input_y->text().replace(",", ".").toFloat(), ui.input_z->text().replace(",", ".").toFloat()};
    Vector3d scale = { 1, 1, 1 };
    Vector3d rotation = { 0, 0, 0 };
    if (curve.size() != 0)
    {
        Scene::ObjectMeta::ObjectProps props("obj", true, Transformation::getResultMatrix(position, scale, rotation));
        const std::shared_ptr<BaseObject> model = std::make_shared<MeshObject>(curve, Color(qRed(m_color.rgb()), qGreen(m_color.rgb()), qBlue(m_color.rgb())), ui.input_rot_cnt->text().toInt());
        m_app->getActiveScene()->m_scene->addObject(std::make_shared<Scene::ObjectMeta>(props, model, nullptr));
    }
    else
    {
        createMessage("Error", "Invalid function");
        return;
    }
}

void mainwindow::btnClearStageClicked()
{
    try
        {
            m_interface->deleteAllObject();
        }
    catch (const std::exception &error)
        {
            createMessage("Error", error.what());
            return;
        }
    const auto source = ObjectCreatorSolution::create("D:/5sem/cg_cp/new/data/planets/light.yaml");
    const auto model = source->load();
    Vector3d position = { 500, 0, -500 };
    Vector3d scale = { 1, 1, 1 };
    Vector3d rotation = { 0, 0, 0 };
    Scene::ObjectMeta::ObjectProps props("light", true, Transformation::getResultMatrix(position, scale, rotation));
    m_app->getActiveScene()->m_scene->addObject(std::make_shared<Scene::ObjectMeta>(props, model, nullptr));
    m_interface->draw();
}

//void mainwindow::btnLoadModelClicked() 
//{
//    auto path = QFileDialog::getOpenFileName(nullptr, "Загрузка модели","D:/5sem/cg_cp/cg/app/data","Text files (*.yaml)");
//    if (path.isNull()) 
//    {
//        createMessage("Error", "No file");
//        return;
//    }
//    
//    int objectId = -1;
//    try
//    {
//        objectId = m_interface->loadScene(path.toStdString());
//        std::shared_ptr<BaseDrawer> drawer = DrawerSolution::create<QtFactory>(scene);
//        m_app->getActiveScene()->m_scene->setDrawer(drawer);
//        m_interface->newCamera();
//        m_app->getActiveScene()->m_scene->draw();
//        mgr = m_app->getActiveScene()->m_scene->getAnimationManager();
//        updateTable();
//
//        QTimer *timer = new QTimer(this);
//        connect(timer, &QTimer::timeout, this, []() {mgr->animateAll(); });
//        timer->start(1000 / 60);
//
//    }
//    catch (const std::exception &error)
//    {
//        createMessage("Error", error.what());
//        return;
//    }
//     auto fileName = QFileInfo(path.toUtf8().data()).fileName();
//     //ui.comboBox_2->addItem(fileName, objectId);
//     //ui.comboBox_2->setCurrentIndex(ui.comboBox_2->count() - 1);
//}

//void mainwindow::btnDeleteModelClicked() {
//    if (ui.comboBox_2->count() == 0)
//    {
//        createMessage("Error", "No objects");
//        return;
//    }
//
//    try
//    {
//        m_interface->deleteObject(ui.comboBox_2->currentData().toInt());
//    }
//    catch (const std::exception &error)
//    {
//        createMessage("Error", error.what());
//        return;
//    }
//    ui.comboBox_2->removeItem(ui.comboBox_2->currentIndex());
//    m_interface->draw();
//}

//void mainwindow::btnDeleteAllModelClicked() {
//    if (ui.comboBox_2->count() == 0)
//    {
//        createMessage("Error", "No objects");
//        return;
//    }
//    try
//    {
//        m_interface->deleteAllObject();
//    }
//    catch (const std::exception &error)
//    {
//        createMessage("Error", error.what());
//        return;
//    }
//    ui.comboBox_2->clear();
//    m_interface->draw();
//}

//void mainwindow::btnUndoClicked()
//{
//    if (ui.comboBox_2->count() == 0)
//    {
//        createMessage("Error", "No objects");
//        return;
//    }
//    m_interface->restoreState(ui.comboBox_2->currentData().toInt());
//}

void mainwindow::createMessage(const std::string &title, const std::string &text)
{
    auto msg = QMessageBox();
    msg.setText(QString::fromStdString(text));
    msg.setWindowTitle(QString::fromStdString(title));
    msg.exec();
}
