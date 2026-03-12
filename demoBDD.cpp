#include "demoBDD.h"
#include <qsqlquery.h>
#include <qdebug.h>

demoBDD::demoBDD(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
	db = QSqlDatabase::addDatabase("QMYSQL");
    
	db.setHostName("172.29.19.237"); //mon up de phpmyadmiun
	db.setUserName("basic"); 
	db.setPassword("basic");
	db.setDatabaseName("demoIHM"); //le nom de la base de données que j'ai créé dans phpmyadmin

	if (db.open()) {


		ui.DBStatutsLabel->setText("Status BDD : Connected");

		QSqlQuery query("SELECT id, username, password FROM User;");

		if (query.size() > 0)
		{
			model = new QStandardItemModel(query.size(), 3, this);
			model->setHeaderData(0, Qt::Horizontal, "ID");
			model->setHeaderData(1, Qt::Horizontal, "Username");
			model->setHeaderData(2, Qt::Horizontal, "Password");

			int lineCounter = 0;
			while (query.next()) {

				//QString username = query.value(1).toString();
				//qDebug() << "Username: " << username;
				int id = query.value("id").toInt();
				QString username = query.value("username").toString();
				QString password = query.value("password").toString();

				model->setItem(lineCounter, 0, new QStandardItem(QString::number(id)));
				model->setItem(lineCounter, 1, new QStandardItem(username));
				model->setItem(lineCounter, 2, new QStandardItem(password));


				lineCounter++;
			}
			ui.RequestResultTableView->setModel(model);
			ui.RequestResultTableView->show();
		}
	}
	else {
		ui.DBStatutsLabel->setText("Status BDD : Not Connected");
	}
}

demoBDD::~demoBDD()
{}

