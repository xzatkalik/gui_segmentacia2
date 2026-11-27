#include <QStack>
#ifndef PAINTWIDGET_H
#define PAINTWIDGET_H

#include <QColor>
#include <QImage>
#include <QPoint>
#include <QWidget>
#include <QtWidgets>
#include <QLabel>
#include <iostream>
#include <QVector>
#include <QQueue>
#include <vector>
#include <algorithm> 
#include "graf.h"
#include "graf2.h"
#include <QProgressDialog>
#include <QProgressBar>

#include"ui_mypainter.h"

/*
typedef struct vrchol {
	QColor farba;
	struct vrchol *top;
	struct vrchol *bottom;
	struct vrchol *right;
	struct vrchol *left;

};*/

/*typedef struct hrana {
	struct vrchol *first;
	struct vrchol *second;
	bool direction;
	int capacity;
	int value;

};*/

typedef struct hrana
{
	int kapacita;
	int bod1;
	int bod2;
}hrana;
typedef struct vrchol
{
	//int index;
	int kapcita_s;
	int kapacita_t;
	int kapacity[4];
	int indexy_susedov[4];
}vrchol;
class PaintWidget : public QWidget
{
	Q_OBJECT

public:
	PaintWidget(Ui::MyPainterClass *parentUI, QWidget *parent = 0);

	bool openImage(const QString &fileName);
	bool newImage(int x, int y);
	bool saveImage(const QString &fileName);
	void setPenColor(const QColor &newColor);
	void setPenWidth(int newWidth);

	void zobraz_pixely(bool objekt);

	bool isModified() const { return modified; }
	QColor penColor() const { return myPenColor; }
	int penWidth() const { return myPenWidth; }

	void segmentacia();
	void greyscale();
	void reset_pixelov();


	public slots:
	void clearImage();

	void segmentacia2();

	void segmentacia_objekt();
	void segmentacia_push();
	void krok_spat();

	void prepis_data();

	int preved_obrazok_na_graf();

	int preved_obrazok_na_graf_farebny();

	void graf_test();

	void segmentacia_push_BACKUP();

protected:
	void mousePressEvent(QMouseEvent *event) Q_DECL_OVERRIDE;
	void mouseMoveEvent(QMouseEvent *event) Q_DECL_OVERRIDE;
	void mouseReleaseEvent(QMouseEvent *event) Q_DECL_OVERRIDE;
	void paintEvent(QPaintEvent *event) Q_DECL_OVERRIDE;
	void resizeEvent(QResizeEvent *event) Q_DECL_OVERRIDE;
	void mouseDoubleClickEvent(QMouseEvent *event);

private:
	Ui::MyPainterClass *ui;

	void drawLineTo(const QPoint &endPoint);
	void pridaj_bod_semienka(const QPoint &pt, bool je_objekt);
	void zmaz_body_v_okoli(const QPoint &pt);
	void resizeImage(QImage *image, const QSize &newSize);

	
	std::vector<int> pixely;
	std::vector<QPoint> o_indexy;
	std::vector<QPoint> b_indexy;

	int priemer(std::vector<QPoint> vekt);
	bool najdi_binarny_cyklus(int* pole, int velkost, int hladany);



	bool modified;
	bool painting;
	int myPenWidth;
	QColor myPenColor;
	QImage image;
	QImage povodny_obrazok;
	QStack<QImage> historia_obrazkov;
	QPoint lastPoint;

	graf2 pracovny;
	QVector<int> indexy_vrcholy;
	QVector<bool> najdene;
	bool segmentacia_bola;
};

#endif // PAINTWIDGET_H
