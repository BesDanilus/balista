#include "widget.h"
#include <QDebug>
#include <QGroupBox>

double G = 9.81;

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    // Инициализация структур данных
    px_init = new date_info_px;
    am_init = new date_info_am;
    
    setupUI();
    setupConnections();
    initializeData();
}

Widget::~Widget()
{
    delete px_init;
    delete am_init;
}

void Widget::setupUI()
{
    // Главный layout
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    
    // Левая панель управления
    QWidget *controlWidget = new QWidget(this);
    QVBoxLayout *controlLayout = new QVBoxLayout(controlWidget);
    
    // Правая панель - график
    customPlot = new QCustomPlot(this);
    customPlot->setMinimumSize(600, 500);

    // === ГРУППА: РАСПОЛОЖЕНИЕ ===
    QGroupBox *locationGroup = new QGroupBox("Расположение", controlWidget);
    QVBoxLayout *locationLayout = new QVBoxLayout(locationGroup);
    
    // Координаты пушки
    QHBoxLayout *gunLayout = new QHBoxLayout();
    gunLayout->addWidget(new QLabel("Координаты пушки:"));
    gunLayout->addWidget(new QLabel("X"));
    lineEdit_x = new QLineEdit();
    gunLayout->addWidget(lineEdit_x);
    gunLayout->addWidget(new QLabel("Y"));
    lineEdit_y = new QLineEdit();
    gunLayout->addWidget(lineEdit_y);
    locationLayout->addLayout(gunLayout);
    
    // Координаты цели
    QHBoxLayout *targetLayout = new QHBoxLayout();
    targetLayout->addWidget(new QLabel("Координаты цели:"));
    targetLayout->addWidget(new QLabel("X"));
    lineEdit_x_c = new QLineEdit();
    targetLayout->addWidget(lineEdit_x_c);
    targetLayout->addWidget(new QLabel("Y"));
    lineEdit_y_c = new QLineEdit();
    targetLayout->addWidget(lineEdit_y_c);
    locationLayout->addLayout(targetLayout);
    
    controlLayout->addWidget(locationGroup);

    // === ГРУППА: УГЛЫ ===
    QGroupBox *anglesGroup = new QGroupBox("Углы наведения", controlWidget);
    QVBoxLayout *anglesLayout = new QVBoxLayout(anglesGroup);
    
    // Поля ввода углов
    QHBoxLayout *angleInputLayout = new QHBoxLayout();
    angleInputLayout->addWidget(new QLabel("Угол азимут"));
    lineEdit_ugAz = new QLineEdit();
    angleInputLayout->addWidget(lineEdit_ugAz);
    angleInputLayout->addWidget(new QLabel("Угол места"));
    lineEdit_ugMest = new QLineEdit();
    angleInputLayout->addWidget(lineEdit_ugMest);
    anglesLayout->addLayout(angleInputLayout);
    
    // Слайдер азимута
    QHBoxLayout *azimuthLayout = new QHBoxLayout();
    azimuthLayout->addWidget(new QLabel("Азимут:"));
    horizontalSlider_azim = new QSlider(Qt::Horizontal);
    horizontalSlider_azim->setMinimum(-180);
    horizontalSlider_azim->setMaximum(180);
    azimuthLayout->addWidget(horizontalSlider_azim);
    anglesLayout->addLayout(azimuthLayout);
    
    // Слайдер места
    QHBoxLayout *elevationLayout = new QHBoxLayout();
    elevationLayout->addWidget(new QLabel("Место:"));
    horizontalSlider_mest = new QSlider(Qt::Horizontal);
    horizontalSlider_mest->setMinimum(0);
    horizontalSlider_mest->setMaximum(89);
    elevationLayout->addWidget(horizontalSlider_mest);
    anglesLayout->addLayout(elevationLayout);
    
    controlLayout->addWidget(anglesGroup);

    // === ГРУППА: ПАРАМЕТРЫ СНАРЯДА ===
    QGroupBox *projectileGroup = new QGroupBox("Параметры снаряда", controlWidget);
    QVBoxLayout *projectileLayout = new QVBoxLayout(projectileGroup);
    
    // Скорость
    QHBoxLayout *speedLayout = new QHBoxLayout();
    speedLayout->addWidget(new QLabel("Скорость снаряда"));
    lineEdit_speed = new QLineEdit();
    speedLayout->addWidget(lineEdit_speed);
    projectileLayout->addLayout(speedLayout);
    
    // Масса
    QHBoxLayout *massLayout = new QHBoxLayout();
    massLayout->addWidget(new QLabel("Масса снаряда"));
    lineEdit_mass = new QLineEdit();
    massLayout->addWidget(lineEdit_mass);
    projectileLayout->addLayout(massLayout);
    
    // Заряд
    QHBoxLayout *chargeLayout = new QHBoxLayout();
    chargeLayout->addWidget(new QLabel("Пороховой заряд"));
    lineEdit_prx_z = new QLineEdit();
    chargeLayout->addWidget(lineEdit_prx_z);
    projectileLayout->addLayout(chargeLayout);
    
    controlLayout->addWidget(projectileGroup);

    // === КНОПКА РАСЧЕТА ===
    pushButton = new QPushButton("Расчет траектории", controlWidget);
    controlLayout->addWidget(pushButton);

    // === РЕЗУЛЬТАТЫ ===
    QGroupBox *resultsGroup = new QGroupBox("Результаты", controlWidget);
    QVBoxLayout *resultsLayout = new QVBoxLayout(resultsGroup);
    
    label_dl = new QLabel("Дальность до цели: -");
    label_t = new QLabel("Время полета: -");
    label_ugM = new QLabel("Угол места: -");
    label_ugAz = new QLabel("Угол азимута: -");
    
    resultsLayout->addWidget(label_dl);
    resultsLayout->addWidget(label_t);
    resultsLayout->addWidget(label_ugM);
    resultsLayout->addWidget(label_ugAz);
    
    controlLayout->addWidget(resultsGroup);
    
    // Добавляем растягивающийся spacer
    controlLayout->addStretch();
    
    // Финальная компоновка
    mainLayout->addWidget(controlWidget);
    mainLayout->addWidget(customPlot);
    
    // Настройка графика
    setupPlot();
}

void Widget::setupPlot()
{
    customPlot->setInteraction(QCP::iRangeZoom, true);
    customPlot->setInteraction(QCP::iRangeDrag, true);
    customPlot->axisRect()->setRangeDrag(Qt::Horizontal | Qt::Vertical);
    customPlot->axisRect()->setRangeZoom(Qt::Horizontal | Qt::Vertical);
    customPlot->xAxis2->setVisible(true);
    customPlot->yAxis2->setVisible(true);
    customPlot->xAxis2->setTicks(false);
    customPlot->yAxis2->setTicks(false);
    customPlot->xAxis2->setTickLabels(false);
    customPlot->yAxis2->setTickLabels(false);
    customPlot->xAxis->setRange(-1, 10000);
    customPlot->yAxis->setRange(-1, 1000);
    customPlot->yAxis->setTickLabelColor(Qt::blue);

    graphic_tr_Curve = new QCPCurve(customPlot->xAxis, customPlot->yAxis);
    customPlot->addPlottable(graphic_tr_Curve);
    graphic_tr_Curve->setPen(QPen(QColor(Qt::blue)));
    graphic_tr_Curve->setName("traect");
    customPlot->legend->setVisible(false);
}

void Widget::setupConnections()
{
    connect(pushButton, &QPushButton::clicked, this, &Widget::on_pushButton_clicked);
    connect(horizontalSlider_azim, &QSlider::valueChanged, this, &Widget::MoveEvent_az);
    connect(horizontalSlider_mest, &QSlider::valueChanged, this, &Widget::MoveEvent_mest);
}

void Widget::initializeData()
{
    // Инициализация начальных параметров
    px_init->x = 0;     px_init->y = 0;
    px_init->x_c = 10000; px_init->y_c = 0;
    px_init->ug_az = 0; px_init->ug_mest = 45;
    
    am_init->speed = 500;
    am_init->mass = 0;
    am_init->prx_z = 0;

    // Применение настроек
    lineEdit_x->setText(QString::number(px_init->x));
    lineEdit_y->setText(QString::number(px_init->y));
    lineEdit_x_c->setText(QString::number(px_init->x_c));
    lineEdit_y_c->setText(QString::number(px_init->y_c));
    lineEdit_ugAz->setText(QString::number(px_init->ug_az));
    lineEdit_ugMest->setText(QString::number(px_init->ug_mest));
    
    lineEdit_speed->setText(QString::number(am_init->speed));
    lineEdit_mass->setText(QString::number(am_init->mass));
    lineEdit_prx_z->setText(QString::number(am_init->prx_z));
    
    horizontalSlider_azim->setValue(px_init->ug_az);
    horizontalSlider_mest->setValue(px_init->ug_mest);
}

// Остальные методы остаются без изменений
void Widget::MoveEvent_az(int i)
{
    lineEdit_ugAz->setText(QString::number(i));
}

void Widget::MoveEvent_mest(int i)
{
    lineEdit_ugMest->setText(QString::number(i));
}

void Widget::on_pushButton_clicked()
{
    rearm_data();
    result_f_dl(px_init, am_init);
    result_angle_um(px_init, am_init);

    px_init->ug_mest = result_angle_um(px_init, am_init);
    lineEdit_ugMest->setText(QString::number(px_init->ug_mest));
    trace_tr_P(px_init, am_init);

    // Вывод результатов
    label_dl->setText("Дальность до цели: " + QString::number(result_f_dl(px_init, am_init)));
    label_t->setText("Время полета: " + QString::number(result_time(px_init, am_init)));
    label_ugM->setText("Угол места: " + QString::number(result_angle_um(px_init, am_init)));
    label_ugAz->setText("Угол азимута: " + lineEdit_ugAz->text());
}

double Widget::result_dl(date_info_px* px)
{
    return sqrt(pow(px->x_c - px->x, 2) + pow(px->y_c - px->y, 2));
}

double Widget::result_angle_um(date_info_px* px, date_info_am* am)
{
    return 0.5 * asin(result_dl(px) * G / pow(am->speed, 2)) * 180 / M_PI;
}

double Widget::result_time(date_info_px* px, date_info_am* am)
{
    return (2 * am->speed * sin(result_angle_um(px, am) * M_PI / 180)) / G;
}

double Widget::result_f_dl(date_info_px* px, date_info_am* am)
{
    return am->speed * cos(px->ug_mest * M_PI / 180) * result_time(px, am);
}

void Widget::rearm_data()
{
    px_init->x = lineEdit_x->text().toDouble();
    px_init->y = lineEdit_y->text().toDouble();
    px_init->x_c = lineEdit_x_c->text().toDouble();
    px_init->y_c = lineEdit_y_c->text().toDouble();
    px_init->ug_az = lineEdit_ugAz->text().toDouble();
    px_init->ug_mest = lineEdit_ugMest->text().toDouble();
    
    am_init->speed = lineEdit_speed->text().toDouble();
    am_init->mass = lineEdit_mass->text().toDouble();
    am_init->prx_z = lineEdit_prx_z->text().toDouble();
    
    horizontalSlider_azim->setValue(px_init->ug_az);
    horizontalSlider_mest->setValue(px_init->ug_mest);
}

void Widget::trace_tr_P(date_info_px* px, date_info_am* am)
{
    bufx.clear();
    bufy.clear();

    int time = result_time(px, am);

    for(double t = 0; t < time + 1; t++)
    {
        double x = am->speed * cos(px->ug_mest * M_PI / 180) * t;
        bufx << x;

        double y = am->speed * sin(px->ug_mest * M_PI / 180) * t - G * pow(t, 2) / 2;
        bufy << y;
    }
    
    qDebug() << px->ug_mest;
    graphic_tr_Curve->setData(bufx, bufy);
    customPlot->replot();
}