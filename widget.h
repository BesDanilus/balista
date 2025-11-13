#pragma once 

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSlider>
#include <QGroupBox>
#include "qcustomplot.h"

struct date_info_px{
    double x,y;
    double x_c,y_c;
    double ug_kurs;
    double ug_az;
    double ug_mest;
};

struct date_info_am{
    double speed;
    double mass;
    double prx_z;
};

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_pushButton_clicked();
    void MoveEvent_az(int i);
    void MoveEvent_mest(int i);

    double result_dl(date_info_px* px);
    double result_angle_um(date_info_px* px, date_info_am* am);
    double result_time(date_info_px* px, date_info_am* am);
    double result_f_dl(date_info_px* px, date_info_am* am);

    void trace_tr_P(date_info_px* px, date_info_am* am);
    void rearm_data();

private:
    void setupUI();
    void setupConnections();
    void setupPlot();
    void initializeData();
    // Основные виджеты
    QCustomPlot *customPlot;
    QPushButton *pushButton;

    // Поля ввода
    QLineEdit *lineEdit_x, *lineEdit_y;
    QLineEdit *lineEdit_x_c, *lineEdit_y_c;
    QLineEdit *lineEdit_ugAz, *lineEdit_ugMest;
    QLineEdit *lineEdit_speed, *lineEdit_mass, *lineEdit_prx_z;
    
    // Слайдеры
    QSlider *horizontalSlider_azim, *horizontalSlider_mest;
    
    // Метки результатов
    QLabel *label_dl, *label_t, *label_ugM, *label_ugAz;

    QVector<double> bufx;
    QVector<double> bufy;
    QCPCurve* graphic_tr_Curve;

    date_info_px* px_init;
    date_info_am* am_init;
};

