#include <QElapsedTimer>
#include <algorithm>
#include "paintwidget.h"

using namespace std;

PaintWidget::PaintWidget(Ui::MyPainterClass *parentUI, QWidget *parent)
	: QWidget(parent)
{
	ui = parentUI;

	setAttribute(Qt::WA_StaticContents);
	modified = false;
	painting = false;
	myPenWidth = 1;
	myPenColor = Qt::blue;
	segmentacia_bola = false;
}

bool PaintWidget::openImage(const QString &fileName)
{
	historia_obrazkov.clear();
	segmentacia_bola = false;

	QImage loadedImage;
	if (!loadedImage.load(fileName))
		return false;

	QSize newSize = loadedImage.size();
	resizeImage(&loadedImage, newSize);
	image = loadedImage.convertToFormat(QImage::Format_RGB32);
	povodny_obrazok = image.copy();
	povodny_obrazok.detach();
	this->resize(image.size());
	this->setMinimumSize(image.size());
	modified = false;


	
		
	
	

	
	update();
	if (o_indexy.size()>0 || b_indexy.size() > 0)
	{
		QMessageBox msgBox;
		msgBox.setWindowTitle("Upozornenie");
		msgBox.setText("V pamati zvolenych pixelov patriacich casti pozadia alebo objektu mate zvoleny jeden alebo viac bodov.");
		msgBox.setInformativeText("Prajete si tuto pamat vycistit?");
		msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
		msgBox.setDefaultButton(QMessageBox::Yes);
		int ret = msgBox.exec();

		switch (ret) {
		case QMessageBox::Yes:
			reset_pixelov();
			break;
		case QMessageBox::No:
			break;
		default:
			break;
		}
	}


	return true;
}

bool PaintWidget::newImage(int x, int y)
{
	QImage loadedImage(x,y,QImage::Format_RGB32);
	loadedImage.fill(qRgb(255, 255, 255));
	QSize newSize = loadedImage.size();
	resizeImage(&loadedImage, newSize);
	image = loadedImage.convertToFormat(QImage::Format_RGB32);
	povodny_obrazok = image.copy();
	povodny_obrazok.detach();
	this->resize(image.size());
	this->setMinimumSize(image.size());
	modified = false;
	update();
	return true;
}

bool PaintWidget::saveImage(const QString &fileName)
{
	QImage visibleImage = image;
	resizeImage(&visibleImage, size());

	if (visibleImage.save(fileName,"png")) {
		modified = false;
		return true;
	}
	else {
		return false;
	}
}

void PaintWidget::setPenColor(const QColor &newColor)
{
	myPenColor = newColor;
}

void PaintWidget::setPenWidth(int newWidth)
{
	myPenWidth = newWidth;
}

void PaintWidget::zobraz_pixely(bool objekt)
{
	//QImage copyimg = image;
	QMessageBox msgBox;
	
	QString text_string;
	text_string.clear();
	
	if (objekt)
	{
		/*QColor farba_tmp;
		farba_tmp.setRed(200);
		farba_tmp.setGreen(0);
		farba_tmp.setBlue(50);*/
		msgBox.setWindowTitle("Object pixels coordinates");
		text_string.push_back("Object pixels coordinates:\n");
		for (int i = 0; i < o_indexy.size(); i++)
		{
			//image.setPixelColor(o_indexy[i], farba_tmp);
			int x = o_indexy[i].x();
			int y = o_indexy[i].y();
			
			text_string.push_back(" x = " + QString::number(x) + " y = " + QString::number(y) + "\n");
		}


		//update();
		
	}
	else
	{
		msgBox.setWindowTitle("Background pixels coordinates");
		text_string.push_back("Background pixels coordinates:\n");
		for (int i = 0; i < b_indexy.size(); i++)
		{
			//image.setPixelColor(o_indexy[i], farba_tmp);
			int x = b_indexy[i].x();
			int y = b_indexy[i].y();

			text_string.push_back(" x = " + QString::number(x) + " y = " + QString::number(y) + "\n");
		}
	}
	msgBox.setText(text_string);
	msgBox.exec();

	//povodny stav
	//image = copyimg;
}

void PaintWidget::greyscale()
{
	QColor farba_tmp;
	int grey;
	for (int i = 0;i < image.width();i++)
	{
		for (int j = 0; j < image.height(); j++) 
		{
			farba_tmp = image.pixelColor(i, j);
			grey = (farba_tmp.red() + farba_tmp.green() + farba_tmp.blue()) / 3;
			farba_tmp.setRed(grey);
			farba_tmp.setGreen(grey);
			farba_tmp.setBlue(grey);
			image.setPixelColor(i, j, farba_tmp);
		}

	}

	update();
}

void PaintWidget::reset_pixelov()
{
	o_indexy.clear();
	b_indexy.clear();
	ui->objekt_pocet->setNum(0);
	ui->pozadie_pocet->setNum(0);
	update();

	std::cout << "RESET" << endl;
}

void PaintWidget::clearImage()
{
	image.fill(qRgb(255, 255, 255));
	modified = true;
	update();
}

void PaintWidget::pridaj_bod_semienka(const QPoint &pt, bool je_objekt)
{
	if (pt.x() < 0 || pt.y() < 0 || pt.x() >= image.width() || pt.y() >= image.height())
		return;

	for (size_t j = 0; j < o_indexy.size(); j++)
	{
		if (o_indexy[j] == pt)
			return;
	}
	for (size_t j = 0; j < b_indexy.size(); j++)
	{
		if (b_indexy[j] == pt)
			return;
	}

	if (je_objekt)
	{
		o_indexy.push_back(pt);
		ui->objekt_pocet->setNum((int)o_indexy.size());
	}
	else
	{
		b_indexy.push_back(pt);
		ui->pozadie_pocet->setNum((int)b_indexy.size());
	}
}

void PaintWidget::zmaz_body_v_okoli(const QPoint &pt)
{
	int r = std::max(6, myPenWidth);
	int r2 = r * r;
	bool zmena = false;

	for (auto it = o_indexy.begin(); it != o_indexy.end(); )
	{
		int dx = it->x() - pt.x();
		int dy = it->y() - pt.y();
		if (dx * dx + dy * dy <= r2)
		{
			it = o_indexy.erase(it);
			zmena = true;
		}
		else
		{
			++it;
		}
	}

	for (auto it = b_indexy.begin(); it != b_indexy.end(); )
	{
		int dx = it->x() - pt.x();
		int dy = it->y() - pt.y();
		if (dx * dx + dy * dy <= r2)
		{
			it = b_indexy.erase(it);
			zmena = true;
		}
		else
		{
			++it;
		}
	}

	if (zmena)
	{
		ui->objekt_pocet->setNum((int)o_indexy.size());
		ui->pozadie_pocet->setNum((int)b_indexy.size());
		update();
	}
}

void PaintWidget::mousePressEvent(QMouseEvent *event)
{
	lastPoint = event->pos();
	if (lastPoint.x() < 0 || lastPoint.y() < 0 || lastPoint.x() >= image.width() || lastPoint.y() >= image.height())
	{
		return;
	}

	if ((event->modifiers() & Qt::ShiftModifier) || event->button() == Qt::MiddleButton)
	{
		zmaz_body_v_okoli(lastPoint);
		return;
	}

	if (event->button() == Qt::LeftButton)
	{
		pridaj_bod_semienka(lastPoint, true);
		update();
	}
	else if (event->button() == Qt::RightButton)
	{
		pridaj_bod_semienka(lastPoint, false);
		update();
	}
}

void PaintWidget::mouseDoubleClickEvent(QMouseEvent *event)
{
	Q_UNUSED(event);
}

void PaintWidget::mouseMoveEvent(QMouseEvent *event)
{
	QPoint pt = event->pos();
	if ((event->modifiers() & Qt::ShiftModifier) || (event->buttons() & Qt::MiddleButton))
	{
		zmaz_body_v_okoli(pt);
		return;
	}

	if (event->buttons() & Qt::LeftButton)
	{
		pridaj_bod_semienka(pt, true);
		update();
	}
	else if (event->buttons() & Qt::RightButton)
	{
		pridaj_bod_semienka(pt, false);
		update();
	}
}

void PaintWidget::mouseReleaseEvent(QMouseEvent *event)
{
	Q_UNUSED(event);
}

void PaintWidget::paintEvent(QPaintEvent *event)
{
	QPainter painter(this);
	QRect dirtyRect = event->rect();
	painter.drawImage(dirtyRect, image, dirtyRect);

	painter.setRenderHint(QPainter::Antialiasing, true);

	// Objekt (zelene body)
	painter.setPen(QPen(QColor(0, 70, 0), 1));
	painter.setBrush(QColor(0, 230, 0, 210));
	for (size_t i = 0; i < o_indexy.size(); i++)
	{
		painter.drawEllipse(o_indexy[i], 3, 3);
	}

	// Pozadie (cervene body)
	painter.setPen(QPen(QColor(90, 0, 0), 1));
	painter.setBrush(QColor(240, 30, 30, 210));
	for (size_t i = 0; i < b_indexy.size(); i++)
	{
		painter.drawEllipse(b_indexy[i], 3, 3);
	}
}

void PaintWidget::resizeEvent(QResizeEvent *event)
{
	QWidget::resizeEvent(event);
}

void PaintWidget::drawLineTo(const QPoint &endPoint)
{
	QPainter painter(&image);
	painter.setPen(QPen(myPenColor, myPenWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
	painter.drawLine(lastPoint, endPoint);
	modified = true;

	int rad = (myPenWidth / 2) + 2;
	update(QRect(lastPoint, endPoint).normalized().adjusted(-rad, -rad, +rad, +rad));
	lastPoint = endPoint;
}

void PaintWidget::resizeImage(QImage *image, const QSize &newSize)
{
	if (image->size() == newSize)
		return;

	QImage newImage(newSize, QImage::Format_RGB32);
	newImage.fill(qRgb(255, 255, 255));
	QPainter painter(&newImage);
	painter.drawImage(QPoint(0, 0), *image);
	*image = newImage;
}

int PaintWidget::priemer(std::vector<QPoint> vekt)
{
	int sucet = 0;
	for (int k = 0; k < vekt.size(); k++)
	{
		sucet += pixely[pracovny.rataj_index(vekt[k].x(), vekt[k].y())];
	}
	int vysledok = sucet / vekt.size();
	return vysledok;
}

bool PaintWidget::najdi_binarny_cyklus(int * pole, int velkost, int hladany)
{
	int lavy_o = 0;
	int pravy_o = velkost - 1;

	while (lavy_o <= pravy_o)
	{
		int stred = (lavy_o + pravy_o) / 2;
		if (pole[stred] < hladany) lavy_o = stred + 1;
		else if (pole[stred] > hladany) pravy_o = stred - 1;
		else return true;
	}
	return false;
}
void PaintWidget::segmentacia2()
{


}
void PaintWidget::segmentacia_objekt()
{
	if (!image.isNull()) {
		if (historia_obrazkov.size() >= 15) historia_obrazkov.removeFirst();
		QImage snap = image.copy();
		snap.detach();
		historia_obrazkov.push(snap);
	}
	segmentacia_bola = true;
	QElapsedTimer timer;
	timer.start();

	int chyba = preved_obrazok_na_graf();
	if (chyba != 0)
	{
		return;
	}

	int n_vrcholov = pracovny.pocet_vrcholov();
	long long max_flow = 0;

	// 1. Predspracovanie ciest dlzky 2 (S -> u -> T)
	for (int i = 0; i < n_vrcholov; i++)
	{
		int value_s = pracovny.daj_kapacita_s(i);
		int value_t = pracovny.daj_kapacita_t(i);
		if (value_s > 0 && value_t > 0)
		{
			int delta = std::min(value_s, value_t);
			pracovny.nastav_tok_s(i, delta);
			pracovny.nastav_tok_t(i, delta);
			max_flow += delta;
		}
	}

	indexy_vrcholy.clear();
	najdene.resize(n_vrcholov);
	QVector<int> predchodca(n_vrcholov, -1);

	QProgressDialog pracujuce_okno("Segmentujem (Edmonds-Karp)...", "Zastav segmentaciu", 0, 0, this);
	pracujuce_okno.setWindowTitle("Segmentacia obrazu");
	pracujuce_okno.show();
	pracujuce_okno.setWindowModality(Qt::WindowModal);

	// 2. Hlavna slucka Edmonds-Karp (BFS hladanie najkratsich zlepsujucich ciest v rezidualnom grafe)
	bool uspech = true;
	int iter = 0;
	while (uspech)
	{
		uspech = false;
		iter++;
		if (iter % 50 == 0)
		{
			QApplication::processEvents();
			if (pracujuce_okno.wasCanceled())
				break;
		}

		QQueue<int> fronta;
		for (int i = 0; i < n_vrcholov; i++)
		{
			najdene[i] = false;
			predchodca[i] = -1;
			if (pracovny.daj_rezerva_s(i) > 0)
			{
				fronta.enqueue(i);
				najdene[i] = true;
			}
		}

		int ciel_t = -1;
		while (!fronta.isEmpty())
		{
			int u = fronta.dequeue();
			if (pracovny.daj_rezerva_t(u) > 0)
			{
				ciel_t = u;
				uspech = true;
				break;
			}

			for (int d = 0; d < 4; d++)
			{
				int v = pracovny.najdi_suseda_rezerva_smer(u, d);
				if (v > -1 && !najdene[v])
				{
					najdene[v] = true;
					predchodca[v] = u;
					fronta.enqueue(v);
				}
			}
		}

		if (uspech && ciel_t > -1)
		{
			QVector<int> cesta;
			int curr = ciel_t;
			while (curr != -1)
			{
				cesta.push_back(curr);
				curr = predchodca[curr];
			}

			int rezerva_minimum = std::min(pracovny.daj_rezerva_s(cesta.back()), pracovny.daj_rezerva_t(cesta.front()));
			for (int i = 0; i < cesta.size() - 1; i++)
			{
				int rez = pracovny.daj_rezerva_n(cesta[i + 1], cesta[i]);
				if (rez < rezerva_minimum)
					rezerva_minimum = rez;
			}

			pracovny.nastav_tok_s(cesta.back(), pracovny.daj_tok_s(cesta.back()) + rezerva_minimum);
			pracovny.nastav_tok_t(cesta.front(), pracovny.daj_tok_t(cesta.front()) + rezerva_minimum);
			for (int i = 0; i < cesta.size() - 1; i++)
			{
				pracovny.pridaj_tok_n_susedov(cesta[i + 1], cesta[i], rezerva_minimum);
			}
			max_flow += rezerva_minimum;
		}
	}

	// 3. Rekonstrukcia minimalneho rezu (dosiahnutelnost z S v rezidualnom grafe)
	indexy_vrcholy.clear();
	for (int i = 0; i < n_vrcholov; i++)
	{
		najdene[i] = false;
		if (pracovny.daj_rezerva_s(i) > 0)
		{
			indexy_vrcholy.push_back(i);
			najdene[i] = true;
		}
	}

	for (int i = 0; i < indexy_vrcholy.size(); i++)
	{
		for (int d = 0; d < 4; d++)
		{
			int isused = pracovny.najdi_suseda_rezerva_smer(indexy_vrcholy[i], d);
			if (isused > -1 && !najdene[isused])
			{
				indexy_vrcholy.push_back(isused);
				najdene[isused] = true;
			}
		}
	}

	std::cout << "[Edmonds-Karp] Max flow: " << max_flow << " | Cas: " << timer.elapsed() << " ms | Objekt pixelov: " << indexy_vrcholy.size() << std::endl;
	prepis_data();
}

void PaintWidget::graf_test()
{
	int rozmer_x = 4;
	int rozmer_y = 3;
	int size = rozmer_x * rozmer_y;

	pracovny.vytvor(rozmer_x, rozmer_y, size);
	
	for (int j = 0; j < rozmer_y; j++)
	{
		for (int i = 0; i < rozmer_x; i++)
		{
			std::cout << i << " a " << j << " ma index: " << pracovny.rataj_index(i,j) << endl;
		}
			
	}
	std::cout << endl << "PO PREVODE SPAT" << endl;
	for (int i = 0; i < size; i++)
	{
		QPoint bod = pracovny.daj_bod(i);
		std::cout << i << " index ma suradnice: " << bod.x() << " a " << bod.y() << endl;
		
	}



	/*for (int i = 0; i < size; i++)
	{
		cout << i << " sused hore: " << pracovny.najdi_n_suseda(i, 0);
		cout << " sused pravo: " << pracovny.najdi_n_suseda(i, 1); 
		cout << " sused dole: " << pracovny.najdi_n_suseda(i, 2);
		cout << " sused lavo: " << pracovny.najdi_n_suseda(i, 3);
		cout << endl;
	}
	*/
	for (int i = 0; i < size; i++)
	{
		pracovny.nastav_kapacita_n_vertikalne(i, 5);
		pracovny.nastav_kapacita_n_horizontalne(i, 5);
	}
	
	pracovny.nastav_kapacita_n_vertikalne(1, 5);
	pracovny.nastav_kapacita_n_horizontalne(1, 5);
		for (int j = 0; j < rozmer_y; j++)
			for (int i = 0; i < rozmer_x; i++)
		{
			{
				int in = pracovny.rataj_index(i,j);
				std::cout <<i << " a " << j << "\t" << in << " sused hore: " << pracovny.najdi_n_suseda(in, 0);
				std::cout << " sused pravo: " << pracovny.najdi_n_suseda(in, 1);
				std::cout << " sused dole: " << pracovny.najdi_n_suseda(in, 2);
				cout << " sused lavo: " << pracovny.najdi_n_suseda(in, 3);
				cout << endl;

				cout << i << " a " << j << "\t" << in << " sused hore: " << pracovny.najdi_n_suseda_skapacitou(in, 0);
				cout << " sused pravo: " << pracovny.najdi_n_suseda_skapacitou(in, 1);
				cout << " sused dole: " << pracovny.najdi_n_suseda_skapacitou(in, 2);
				cout << " sused lavo: " << pracovny.najdi_n_suseda_skapacitou(in, 3);
				cout << endl;
			}
		}
		
		//pracovny.vypis_s();
		for (int in = 0; in < size; in++) {
			cout <<  in << " sused hore: " << pracovny.najdi_n_kapacita(in, 0);
			cout << " sused pravo: " << pracovny.najdi_n_kapacita(in, 1);
			cout << " sused dole: " << pracovny.najdi_n_kapacita(in, 2);
			cout << " sused lavo: " << pracovny.najdi_n_kapacita(in, 3);
			cout << endl;
		}

		pracovny.nastav_n_vsmere(6, 3, -40);
		pracovny.nastav_n_vsmere(6, 2, -20);
		pracovny.nastav_n_vsmere(6, 1, -40);
		pracovny.nastav_n_vsmere(6, 0, -20);

		pracovny.nastav_n_vsmere(10, 1, -40);
		pracovny.nastav_n_vsmere(10, 0, -20);
		

		for (int j = 0; j < rozmer_y; j++)
			for (int i = 0; i < rozmer_x; i++)
			{
				{
					int in = pracovny.rataj_index(i, j);
					cout << i << " a " << j << "\t" << in << " sused hore: " << pracovny.najdi_n_suseda(in, 0);
					cout << " sused pravo: " << pracovny.najdi_n_suseda(in, 1);
					cout << " sused dole: " << pracovny.najdi_n_suseda(in, 2);
					cout << " sused lavo: " << pracovny.najdi_n_suseda(in, 3);
					cout << endl;

					cout << i << " a " << j << "\t" << in << " sused hore: " << pracovny.najdi_n_suseda_skapacitou(in, 0);
					cout << " sused pravo: " << pracovny.najdi_n_suseda_skapacitou(in, 1);
					cout << " sused dole: " << pracovny.najdi_n_suseda_skapacitou(in, 2);
					cout << " sused lavo: " << pracovny.najdi_n_suseda_skapacitou(in, 3);
					cout << endl;

				}
			}

		//pracovny.vypis_s();
		for (int in = 0; in < size; in++) {
			cout << in << " sused hore: " << pracovny.najdi_n_kapacita(in, 0);
			cout << " sused pravo: " << pracovny.najdi_n_kapacita(in, 1);
			cout << " sused dole: " << pracovny.najdi_n_kapacita(in, 2);
			cout << " sused lavo: " << pracovny.najdi_n_kapacita(in, 3);
			cout << endl;
		}
		cout << "----HLADANIE SUSEDOV S KAPACITAMI---" << endl;

		for (int in = 0; in < size; in++) {
			cout << in << " sused hore kapacita: " << pracovny.kapacita_n_susedov(in, pracovny.najdi_n_suseda(in, 0));
			cout << " sused pravo kapacita: " << pracovny.kapacita_n_susedov(in, pracovny.najdi_n_suseda(in, 1));
			cout << " sused dole kapacita: " << pracovny.kapacita_n_susedov(in, pracovny.najdi_n_suseda(in, 2));
			cout << " sused lavo kapacita: " << pracovny.kapacita_n_susedov(in, pracovny.najdi_n_suseda(in, 3));
			cout << endl;

		}

}

void PaintWidget::segmentacia_push()
{
	if (!image.isNull()) {
		if (historia_obrazkov.size() >= 15) historia_obrazkov.removeFirst();
		QImage snap = image.copy();
		snap.detach();
		historia_obrazkov.push(snap);
	}
	segmentacia_bola = true;
	QElapsedTimer timer;
	timer.start();

	int chyba = preved_obrazok_na_graf();
	if (chyba != 0)
	{
		return;
	}

	int n_vrcholov = pracovny.pocet_vrcholov();
	int s_vyska = n_vrcholov; // Kanonicka vyska zdroja h(S) = |V|

	QVector<int> nadbytok(n_vrcholov, 0);
	QVector<int> vyska(n_vrcholov, 0);
	QQueue<int> indexy_nadbytkov;
	najdene.resize(n_vrcholov);
	for (int i = 0; i < n_vrcholov; i++)
	{
		najdene[i] = false;
	}

	long long max_flow_t = 0;

	// 1. Inicializacia preflow: presytenie vsetkych hran zo zdroja S
	for (int i = 0; i < n_vrcholov; i++)
	{
		int value_s = pracovny.daj_kapacita_s(i);
		int value_t = pracovny.daj_kapacita_t(i);

		if (value_s > 0)
		{
			pracovny.nastav_tok_s(i, value_s);
			if (value_t > 0)
			{
				int delta_t = std::min(value_s, value_t);
				pracovny.nastav_tok_t(i, delta_t);
				max_flow_t += delta_t;
				nadbytok[i] = value_s - delta_t;
			}
			else
			{
				nadbytok[i] = value_s;
			}

			if (nadbytok[i] > 0)
			{
				vyska[i] = 1;
				indexy_nadbytkov.enqueue(i);
				najdene[i] = true;
			}
		}
	}

	QProgressDialog pracujuce_okno("Segmentujem (Push-Relabel)...", "Zastav segmentaciu", 0, 0, this);
	pracujuce_okno.setWindowTitle("Segmentacia obrazu");
	pracujuce_okno.show();
	pracujuce_okno.setWindowModality(Qt::WindowModal);

	long long krok = 0;
	// 2. Hlavna slucka Push-Relabel (FIFO discharge)
	while (!indexy_nadbytkov.isEmpty())
	{
		krok++;
		if (krok % 2000 == 0)
		{
			QApplication::processEvents();
			if (pracujuce_okno.wasCanceled())
				break;
		}

		int index = indexy_nadbytkov.dequeue();
		najdene[index] = false;

		while (nadbytok[index] > 0)
		{
			bool no_push = true;

			// A) Push do stoku T (h(T) = 0, pripustna hrana len ak h(index) == 1)
			if (vyska[index] == 1 && pracovny.daj_rezerva_t(index) > 0)
			{
				int delta = std::min(nadbytok[index], pracovny.daj_rezerva_t(index));
				pracovny.nastav_tok_t(index, pracovny.daj_tok_t(index) + delta);
				nadbytok[index] -= delta;
				max_flow_t += delta;
				no_push = false;
			}

			// B) Push k susednym pixelom (pripustna hrana len ak h(index) == h(sused) + 1)
			if (nadbytok[index] > 0)
			{
				for (int d = 0; d < 4; d++)
				{
					int sused = pracovny.najdi_suseda_rezerva_smer(index, d);
					if (sused > -1 && vyska[index] == vyska[sused] + 1)
					{
						int rezerva = pracovny.daj_rezerva_n(index, sused);
						int delta = std::min(nadbytok[index], rezerva);
						pracovny.pridaj_tok_n_susedov(index, sused, delta);
						nadbytok[index] -= delta;
						nadbytok[sused] += delta;
						if (!najdene[sused])
						{
							indexy_nadbytkov.enqueue(sused);
							najdene[sused] = true;
						}
						no_push = false;
						if (nadbytok[index] == 0)
							break;
					}
				}
			}

			// C) Push spat k zdroju S po spatnej hrane (pripustna hrana len ak h(index) == h(S) + 1)
			if (nadbytok[index] > 0 && vyska[index] == s_vyska + 1 && pracovny.daj_tok_s(index) > 0)
			{
				int delta = std::min(nadbytok[index], pracovny.daj_tok_s(index));
				pracovny.nastav_tok_s(index, pracovny.daj_tok_s(index) - delta);
				nadbytok[index] -= delta;
				no_push = false;
			}

			// D) Relabel: h(index) = 1 + min { h(v) | c_f(index, v) > 0 }
			if (no_push && nadbytok[index] > 0)
			{
				int min_height = 2 * n_vrcholov + 5;
				if (pracovny.daj_rezerva_t(index) > 0)
				{
					min_height = std::min(min_height, 0);
				}
				for (int d = 0; d < 4; d++)
				{
					int sused = pracovny.najdi_suseda_rezerva_smer(index, d);
					if (sused > -1)
					{
						min_height = std::min(min_height, vyska[sused]);
					}
				}
				if (pracovny.daj_tok_s(index) > 0)
				{
					min_height = std::min(min_height, s_vyska);
				}
				vyska[index] = min_height + 1;
			}
		}
	}

	// 3. Extrakcia minimalneho rezu pomocou BFS zo zdroja S v rezidualnom grafe
	indexy_vrcholy.clear();
	for (int i = 0; i < n_vrcholov; i++)
	{
		najdene[i] = false;
		if (pracovny.daj_rezerva_s(i) > 0)
		{
			indexy_vrcholy.push_back(i);
			najdene[i] = true;
		}
	}

	for (int i = 0; i < indexy_vrcholy.size(); i++)
	{
		for (int d = 0; d < 4; d++)
		{
			int isused = pracovny.najdi_suseda_rezerva_smer(indexy_vrcholy[i], d);
			if (isused > -1 && !najdene[isused])
			{
				indexy_vrcholy.push_back(isused);
				najdene[isused] = true;
			}
		}
	}

	std::cout << "[Push-Relabel] Max flow: " << max_flow_t << " | Cas: " << timer.elapsed() << " ms | Objekt pixelov: " << indexy_vrcholy.size() << std::endl;
	prepis_data();
}

void PaintWidget::prepis_data()
{
	if (segmentacia_bola == false)
	{
		QMessageBox msgBox;
		msgBox.setText("Obrazok este nebol segmentvany");
		msgBox.setInformativeText("Prosim pouzite jednu so segmentacnych funkcii v zalozke segmentacia");
		msgBox.exec();
		return;
	}
	std::cout << "ZAPIS" << endl;
	int rozmer_x = image.width();
	int rozmer_y = image.height();
	QColor farba_tmp;
	for (int i = 0; i < rozmer_x; i++)
	{
		for (int j = 0; j < rozmer_y; j++)
		{
			farba_tmp.setRed(220);
			farba_tmp.setGreen(220);
			farba_tmp.setBlue(220);


			image.setPixelColor(i, j, farba_tmp);
		}
	}

	for (int k = 0; k < indexy_vrcholy.size(); k++)
	{
		QPoint bod = pracovny.daj_bod(indexy_vrcholy[k]);
		int pocet_susedov = 0;
		if (ui->prepinac->isChecked())
		{
			for (int d = 0; d < 4; d++)
			{
			
				int sused = pracovny.najdi_n_suseda_skapacitou(indexy_vrcholy[k], d);
				if (sused > -1 && najdene[sused] == true)
				{
					pocet_susedov++;
				}
			}
			
		}
		else {
			pocet_susedov = 4;
		}
		if (pocet_susedov == 4)
		{
			farba_tmp.setRed(255);
			farba_tmp.setGreen(255);
			farba_tmp.setBlue(255);
		}
		else
		{
			farba_tmp.setRed(0);
			farba_tmp.setGreen(0);
			farba_tmp.setBlue(0);
		}

		image.setPixelColor(bod.x(), bod.y(), farba_tmp);


	}

	update();

}
void PaintWidget::segmentacia_push_BACKUP()
{

	int chyba = preved_obrazok_na_graf();
	if (chyba != 0)
	{
		return;
	}

	//************************************************************************************************
	//HLADANIE
	//*********************************************************************************************
	QProgressDialog pracujuce_okno;
	pracujuce_okno.setLabelText("Segmentujem");
	pracujuce_okno.setWindowTitle("SGMENTATION ON PROGRESS");
	pracujuce_okno.open();


	QVector<int> nadbytok;
	QVector<int> vyska;
	int preflow_s = 0;
	int preflow_t = 0;

	nadbytok.resize(pracovny.pocet_vrcholov());
	vyska.resize(pracovny.pocet_vrcholov());

	//cistenie a zakladne nastavenie
	for (int i = 0; i < pracovny.pocet_vrcholov(); i++)
	{
		nadbytok[i] = 0;
		vyska[i] = 0;
	}//koniec cistenia a zakladneho anstavenia

	QVector<bool> najdene;
	QQueue<int> indexy_nadbytkov;
	//QVector<int> indexy_nadbytkov;
	indexy_nadbytkov.clear();
	najdene.resize(pracovny.pocet_vrcholov());
	for (int index = 0; index < najdene.size(); index++)
	{
		najdene[index] = false;
	}
	/*naplnenie s a t dlzka 2*/
	for (int i = 0; i < pracovny.pocet_vrcholov(); i++)
	{
		int value_s = pracovny.daj_kapacita_s(i);
		int value_t = pracovny.daj_kapacita_t(i);
		if (value_s > 0 && value_t > 0)
		{
			vyska[i] = 1;
			pracovny.nastav_tok_s(i, value_s);

			if (value_t >= value_s)
			{
				pracovny.nastav_tok_t(i, value_s);
				nadbytok[i] = 0;
				preflow_t += value_s;
			}
			else if (value_t < value_s)
			{
				pracovny.nastav_tok_t(i, value_t);
				nadbytok[i] = value_s - value_t;
				//indexy_nadbytkov.push_back(i);
				indexy_nadbytkov.enqueue(i);
				najdene[i] = true;
				preflow_t += value_t;
			}
			preflow_s += value_s;
		}

	}
	std::cout << "DOKONCENIE HRAN O DLZKE 2" << endl;
	/*
	for (int i = 0; i < pracovny.pocet_vrcholov(); i++)
	{
	int value_s = pracovny.daj_kapacita_s(i);
	pracovny.nastav_tok_s(i, value_s);
	nadbytok[i] = value_s;
	vyska[i] = 1;
	preflow_s += value_s;

	}*/

	//std::cout << "tok do systemu: " << preflow_s << " zo systemu: " << preflow_t << endl;

	QVector<int> odkial_vrcholy;
	QVector<int> indexy_vrcholy;
	indexy_vrcholy.clear();
	odkial_vrcholy.clear();

	bool existuje_nadbytok = true;
	if (ui->prepinac->isChecked())
	{
		//while (existuje_nadbytok)
		//{

		//int max_vyska = -1;
		//	int index = -1;


		//for (int k = 0; k < indexy_nadbytkov.size(); k++)
		while (!indexy_nadbytkov.isEmpty())
		{
			//int index = nadbytok[indexy_nadbytkov[k]];
			int index = indexy_nadbytkov.dequeue();

			std::cout << "BEz. " << index << " a pocet " << indexy_nadbytkov.size() << endl;

			while (nadbytok[index] > 0)
			{
				bool no_push = true;
				//susedia t
				/*test na susedov t*/
				if (pracovny.daj_rezerva_t(index) > 0)
				{
					int delta = min(nadbytok[index], pracovny.daj_rezerva_t(index)); //vyber MIN[exces[index], rezerva[index, sused]]
					pracovny.nastav_tok_t(index, pracovny.daj_tok_t(index) + delta);
					nadbytok[index] -= delta;
					no_push = false;

				}/*koniec testu na susedov t*/
				 /*test na susedov*/
				for (int d = 0; d < 4; d++)
				{
					int sused = pracovny.najdi_suseda_rezerva_smer(index, d);
					//susedia n
					if (sused > -1 && d > -1)
					{
						if (vyska[index] > vyska[sused])
						{
							int rezerva = pracovny.daj_rezerva_n(index, sused);
							int delta = min(nadbytok[index], rezerva); //vyber MIN[exces[index], rezerva[index, sused]]
							pracovny.pridaj_tok_n_susedov(index, sused, delta);
							nadbytok[index] -= delta;
							nadbytok[sused] += delta;
							if (najdene[sused] == false)
							{
								//indexy_nadbytkov.push_back(sused);
								indexy_nadbytkov.enqueue(sused);
								najdene[sused] == true;
							}
							no_push = false;
						}
					}

				}/*koniec testu na susedov*/
				 //susedia s
				 /*test na susedov s*/
				if (vyska[index] > pracovny.pocet_vrcholov())
				{
					if (pracovny.daj_tok_s(index) > 0)
					{
						int delta = min(nadbytok[index], pracovny.daj_tok_s(index)); //vyber MIN[exces[index], rezerva[index, sused]]
						pracovny.nastav_tok_s(index, pracovny.daj_tok_s(index) - delta);
						nadbytok[index] -= delta;
						no_push = false;

					}
					else
					{
						cout << "nemam s tok" << endl;
						for (int d = 0; d < 4; d++)
						{
							int sused = pracovny.najdi_n_suseda_skapacitou(index, d);
							if (sused > -1)
							{
								if (vyska[index] > vyska[sused])
								{
									int delta = min(nadbytok[index], pracovny.daj_tok_n(index, d)); //vyber MIN[exces[index], rezerva[index, sused]]
									pracovny.pridaj_tok_n_susedov(index, sused, -1 * delta);
									nadbytok[index] -= delta;
									nadbytok[sused] += delta;
									if (najdene[sused] == false)
									{
										//indexy_nadbytkov.push_back(sused);
										indexy_nadbytkov.enqueue(sused);
										najdene[sused] == true;
									}
									no_push = false;
								}
							}
						}
					}

				}/*koniec testu na susedov s*/






				if (no_push)
				{
					//vyska[index] = vyska[index] + pracovny.pocet_vrcholov() / 4;
					/*int min_height = 10*pracovny.pocet_vrcholov();
					for (int d = -2; d < 4; d++)
					{
					int sused = pracovny.najdi_suseda_rezerva_smer(index, d);
					if (sused == pracovny.pocet_vrcholov() + 1)
					{
					min_height = min(min_height, pracovny.pocet_vrcholov());
					vyska[index] = min_height + 1;
					}
					if (sused == -10)
					{
					min_height = min(min_height, 0);
					vyska[index] = min_height + 1;
					}
					if (sused > -1 && d > -1)
					{
					min_height = min(min_height, vyska[sused]);
					vyska[index] = min_height + 1;
					}
					else
					{
					vyska[index]++;
					}

					}*/
					vyska[index]++;
				}

			}
			najdene[index] = false;
			//indexy_nadbytkov.pop_front();
			int max_vyska = 0;
			for (int i = 0; i < indexy_nadbytkov.size(); i++)
			{
				if (vyska[indexy_nadbytkov[i]] > vyska[max_vyska])
				{
					indexy_nadbytkov.swap(i, 0);
					max_vyska = i;
				}
			}

		}//koniec lezenia fifa



	}//koniec ifu prepinac->ischecked
	 //cout << "porovnanie: " << preflow_s << " a " << preflow_t << endl << endl;
	 /*for (int i = 0; i < pracovny.pocet_vrcholov(); i++)
	 {
	 cout << "nadbytok v i=" << i << " je " << nadbytok[i] << endl;

	 }*/
	cout << "hladanie rezu" << endl;
	for (int i = 0; i < pracovny.pocet_vrcholov(); i++)
	{
		if (pracovny.daj_kapacita_s(i) - pracovny.daj_tok_s(i) > 0)
		{
			indexy_vrcholy.push_back(i);
			odkial_vrcholy.push_back(-1);

			najdene[i] = true;
		}
		//if (vyska[i] > pracovny.daj_tok_s(i))
		/*	if (vyska[i] > pracovny.pocet_vrcholov())
		{
		indexy_vrcholy.push_back(i);
		odkial_vrcholy.push_back(-1);

		najdene[i] = true;
		}*/
	}
	/*for (int i = 0; i < indexy_vrcholy.size(); i++)
	{
	for (int d = 0; d < 4; d++)
	{
	int isused = pracovny.najdi_n_suseda_srezervou(indexy_vrcholy[i], d);
	if (isused > -1)
	{
	if (najdene[isused] == false)
	{
	indexy_vrcholy.push_back(isused);
	najdene[isused] = true;
	}
	}
	}
	}*/

	std::cout << "ZAPIS" << endl;
	int rozmer_x = image.width();
	int rozmer_y = image.height();
	QColor farba_tmp;
	for (int i = 0; i < rozmer_x; i++)
	{
		for (int j = 0; j < rozmer_y; j++)
		{
			farba_tmp.setRed(200);
			farba_tmp.setGreen(200);
			farba_tmp.setBlue(200);

			image.setPixelColor(i, j, farba_tmp);
		}
	}

	for (int k = 0; k < indexy_vrcholy.size(); k++)
	{
		QPoint bod = pracovny.daj_bod(indexy_vrcholy[k]);
		int pocet_susedov = 0;
		for (int d = 0; d < 4; d++)
		{
			/*int sused = pracovny.najdi_n_suseda_skapacitou(indexy_vrcholy[k], d);
			if (sused > -1)
			{
			pocet_susedov++;
			}*/
			/*int sused = pracovny.najdi_n_suseda_skapacitou(indexy_vrcholy[k], d);
			if (sused > -1 && vyska[sused]>pracovny.pocet_vrcholov())
			{
			pocet_susedov++;
			}*/
			pocet_susedov = 4;
		}
		if (pocet_susedov == 4)
		{
			farba_tmp.setRed(255);
			farba_tmp.setGreen(255);
			farba_tmp.setBlue(255);
		}
		else
		{
			farba_tmp.setRed(0);
			farba_tmp.setGreen(0);
			farba_tmp.setBlue(0);
		}

		image.setPixelColor(bod.x(), bod.y(), farba_tmp);


	}

	update();
	pracujuce_okno.cancel();
	pracovny.cisti();




}

int PaintWidget::preved_obrazok_na_graf()
{
	//-----Prevod na graf-----//
	int M; //maximalna hodnota celeho obrazku
	int D; //rozdiel max a min hodnoty obrazka
	double lambda = ui->doubleSpinBox->value(); //vahova konstanta
	int Oavr; //priemerna hodnota objektovycg pixelo
	int Bavr; //priemerna hodnora background pixel
	int rozmer_x = image.width();
	int rozmer_y = image.height();

	if (!image.isGrayscale())
	{
		//cout << "NENI GREYSCALE" << endl;
		QMessageBox msgBox;
		msgBox.setText("Obrazok nie je grayscale");
		msgBox.setInformativeText("Chcete ho previest na greyscale a pokracovat v segmentacii?");
		msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
		msgBox.setDefaultButton(QMessageBox::Yes);
		int ret = msgBox.exec();

		switch (ret) {
		case QMessageBox::Yes:
			greyscale();
			break;
		case QMessageBox::No:
			return 11;
			break;
		default:
			return 10;
			break;
		}
	}
	
	//kontrola object a background pixelov
	if (o_indexy.size() < 1 || b_indexy.size() < 1)
	{
		QMessageBox msgBox;
		msgBox.setWindowTitle("Varovanie!!!");
		msgBox.setText("Musite si zvolit najmenej jeden bod patriaci casti objektu a jeden patriaci casti pozadiu! \nSegmentacia nemoze pokracovat!\nPre zvolenie tychto nastaveni pouzite prave tlacidlo mysi pre volbu bodov pre cast pozadia a lave tlacidlo mysi pre cast objektu.");
		msgBox.exec();
		return 20;
	}
	
	pixely.clear();
	QColor farba_tmp;
	for (int j = 0; j < rozmer_y; j++)
	{
		for (int i = 0; i < rozmer_x; i++)
		{
			farba_tmp = image.pixelColor(i, j);

			//cout << farba_tmp.red() << endl;
			pixely.push_back(farba_tmp.red());

		}
	}
	pracovny.cisti();
	pracovny.vytvor(rozmer_x, rozmer_y, pixely.size());
	
	M = pixely[0];
	D = pixely[0];
	for (int i = 0; i < rozmer_x; i++)
	{
		for (int j = 0; j < rozmer_y; j++)
		{
			int index = pracovny.rataj_index(i, j);
			if (pixely[index] > M)
			{
				M = pixely[index];
			}
			if (pixely[index] < D)
			{
				D = pixely[index];
			}

		}
	}

	D = M - D; //prevod D z minima na rozdiel
	Oavr = priemer(o_indexy);
	Bavr = priemer(b_indexy);

	//--Vytvorenie hran--//
	int infinitum = 10000000;
	
	//s-linky
	for (int i = 0; i < pixely.size(); i++)
	{
		pracovny.nastav_kapacita_s(i, lambda * (M - abs(Oavr - pixely[i])));
	}
	for (int i = 0; i < o_indexy.size(); i++)
	{
		int in = pracovny.rataj_index(o_indexy[i].x(), o_indexy[i].y());
		pracovny.nastav_kapacita_s(in, infinitum);
	}
	for (int i = 0; i < b_indexy.size(); i++)
	{
		int in = pracovny.rataj_index(b_indexy[i].x(), b_indexy[i].y());
		pracovny.nastav_kapacita_s(in, 0);
	}
	//s-linky koniec
	
	//t-linky
	for (int i = 0; i < pixely.size(); i++)
	{
		pracovny.nastav_kapacita_t(i, lambda * (M - abs(Bavr - pixely[i])));
	}
	for (int i = 0; i < o_indexy.size(); i++)
	{
		int in = pracovny.rataj_index(o_indexy[i].x(), o_indexy[i].y());
		pracovny.nastav_kapacita_t(in, 0);
	}
	for (int i = 0; i < b_indexy.size(); i++)
	{
		int in = pracovny.rataj_index(b_indexy[i].x(), b_indexy[i].y());
		pracovny.nastav_kapacita_t(in, infinitum);
	}
	//t-linky koniec
	
	//n-linky
	for (int i = 0; i < pixely.size(); i++)
	{
		int isused = pracovny.najdi_n_suseda(i, 0);
		if (isused > -1)
		{
			pracovny.nastav_kapacita_n_vertikalne(i, D - abs(pixely[i] - pixely[isused]));
		}
		int isused_hor = pracovny.najdi_n_suseda(i, 1);
		if (isused_hor > -1)
		{
			pracovny.nastav_kapacita_n_horizontalne(i, D - abs(pixely[i] - pixely[isused_hor]));
		}
	}
	//n-linky koniec

	//--Koniec Tvorby hran--//
	return 0;
}

int PaintWidget::preved_obrazok_na_graf_farebny()
{
	//-----Prevod na graf-----//
	int M; //maximalna hodnota celeho obrazku
	int D; //rozdiel max a min hodnoty obrazka
	double lambda = ui->doubleSpinBox->value(); //vahova konstanta
	int Oavr; //priemerna hodnota objektovycg pixelo
	int Bavr; //priemerna hodnora background pixel
	int rozmer_x = image.width();
	int rozmer_y = image.height();

	
	//kontrola object a background pixelov
	if (o_indexy.size() < 1 || b_indexy.size() < 1)
	{
		QMessageBox msgBox;
		msgBox.setWindowTitle("Warning!!!");
		msgBox.setText("You must choose at least one background and one object pixel! \n Segmentation algorithm can not continue!");
		msgBox.exec();
		return 20;
	}

	pixely.clear();
	QColor farba_tmp;
	for (int j = 0; j < rozmer_y; j++)
	{
		for (int i = 0; i < rozmer_x; i++)
		{
			farba_tmp = image.pixelColor(i, j);

			//cout << farba_tmp.red() << endl;
			pixely.push_back(farba_tmp.red());

		}
	}
	pracovny.cisti();
	pracovny.vytvor(rozmer_x, rozmer_y, pixely.size());

	M = pixely[0];
	D = pixely[0];
	for (int i = 0; i < rozmer_x; i++)
	{
		for (int j = 0; j < rozmer_y; j++)
		{
			int index = pracovny.rataj_index(i, j);
			if (pixely[index] > M)
			{
				M = pixely[index];
			}
			if (pixely[index] < D)
			{
				D = pixely[index];
			}

		}
	}

	D = M - D; //prevod D z minima na rozdiel
	Oavr = priemer(o_indexy);
	Bavr = priemer(b_indexy);

	//--Vytvorenie hran--//
	int infinitum = 10000000;

	//s-linky
	for (int i = 0; i < pixely.size(); i++)
	{
		pracovny.nastav_kapacita_s(i, lambda * (M - abs(Oavr - pixely[i])));
	}
	for (int i = 0; i < o_indexy.size(); i++)
	{
		int in = pracovny.rataj_index(o_indexy[i].x(), o_indexy[i].y());
		pracovny.nastav_kapacita_s(in, infinitum);
	}
	for (int i = 0; i < b_indexy.size(); i++)
	{
		int in = pracovny.rataj_index(b_indexy[i].x(), b_indexy[i].y());
		pracovny.nastav_kapacita_s(in, 0);
	}
	//s-linky koniec

	//t-linky
	for (int i = 0; i < pixely.size(); i++)
	{
		pracovny.nastav_kapacita_t(i, lambda * (M - abs(Bavr - pixely[i])));
	}
	for (int i = 0; i < o_indexy.size(); i++)
	{
		int in = pracovny.rataj_index(o_indexy[i].x(), o_indexy[i].y());
		pracovny.nastav_kapacita_t(in, 0);
	}
	for (int i = 0; i < b_indexy.size(); i++)
	{
		int in = pracovny.rataj_index(b_indexy[i].x(), b_indexy[i].y());
		pracovny.nastav_kapacita_t(in, infinitum);
	}
	//t-linky koniec

	//n-linky
	for (int i = 0; i < pixely.size(); i++)
	{
		int isused = pracovny.najdi_n_suseda(i, 0);
		if (isused > -1)
		{
			pracovny.nastav_kapacita_n_vertikalne(i, D - abs(pixely[i] - pixely[isused]));
		}
		int isused_hor = pracovny.najdi_n_suseda(i, 1);
		if (isused_hor > -1)
		{
			pracovny.nastav_kapacita_n_horizontalne(i, D - abs(pixely[i] - pixely[isused_hor]));
		}
	}
	//n-linky koniec

	//--Koniec Tvorby hran--//
	return 0;
}



void PaintWidget::krok_spat()
{
	if (historia_obrazkov.isEmpty())
	{
		if (!povodny_obrazok.isNull() && segmentacia_bola)
		{
			image = povodny_obrazok.copy();
			image.detach();
		}
		else
		{
			QMessageBox::information(this, "Historia", "Nie je dostupny ziadny predchadzajuci krok.");
			return;
		}
	}
	else
	{
		image = historia_obrazkov.pop();
		image.detach();
	}

	pracovny.cisti();
	pixely.clear();
	indexy_vrcholy.clear();
	najdene.clear();
	segmentacia_bola = false;
	update();
}
