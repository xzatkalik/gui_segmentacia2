#include "mypainter.h"

MyPainter::MyPainter(QWidget *parent)
	: QMainWindow(parent), ui(new Ui::MyPainterClass)
{
	paintWidget = new PaintWidget(ui);
	
	ui->setupUi(this);

	//ui.setupUi(this);
	//ui.scrollArea->setWidget(&this->paintWidget);
	ui->scrollArea->setWidget(this->paintWidget);
	ui->scrollArea->setBackgroundRole(QPalette::Dark);
}

MyPainter::~MyPainter()
{

}

void MyPainter::ActionOpen()
{
	QString fileName = QFileDialog::getOpenFileName(this, tr("Open File"), "", "image files (*.png *.jpg *.bmp)");
	if (!fileName.isEmpty())
		paintWidget->openImage(fileName);
}

void MyPainter::ActionSave()
{
	QString fileName = QFileDialog::getSaveFileName(this, tr("Save As"), "untitled.png", tr("png Files (*.png)"));
	if (fileName.isEmpty()) {
		return;
	}
	else {
		paintWidget->saveImage(fileName);
	}
}

void MyPainter::EffectClear()
{
	paintWidget->clearImage();
	paintWidget->reset_pixelov();
}

void MyPainter::ActionNew()
{
	paintWidget->newImage(800, 600);
}

void MyPainter::segmentuj()
{
//	paintWidget.segmentacia();
	paintWidget->segmentacia_objekt();
//	paintWidget->graf_test();

}

void MyPainter::grayscale()
{
	paintWidget->greyscale();
}

void MyPainter::cisti()
{
	paintWidget->reset_pixelov();
}
