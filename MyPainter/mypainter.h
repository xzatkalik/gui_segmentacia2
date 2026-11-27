#ifndef MYPAINTER_H
#define MYPAINTER_H

#include <QtWidgets/QMainWindow>
#include "ui_mypainter.h"
#include "paintwidget.h"
#include <QMessageBox>


class MyPainter : public QMainWindow
{
	Q_OBJECT

public:
	MyPainter(QWidget *parent = 0);
	~MyPainter();

public slots:
	void ActionOpen();
	void ActionSave();
	void EffectClear();
	void ActionNew();
	void segmentuj();
	void segmentuj_push();
	void grayscale();
	void cisti();
	void help();
	void show_object();
	void show_back();
	void show_pixels();
	void refresh_edges();


private:
	Ui::MyPainterClass *ui;
	PaintWidget *paintWidget;
};

#endif // MYPAINTER_H
