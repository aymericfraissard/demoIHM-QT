#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_demoBDD.h"
#include <qsqldatabase.h>
#include <qstandarditemmodel.h>

class demoBDD : public QMainWindow
{
    Q_OBJECT

public:
    demoBDD(QWidget *parent = nullptr);
    ~demoBDD();

private:
    Ui::demoBDDClass ui;

    QSqlDatabase db;
	QStandardItemModel* model;
};

