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
}

bool PaintWidget::openImage(const QString &fileName)
{
	QImage loadedImage;
	if (!loadedImage.load(fileName))
		return false;

	QSize newSize = loadedImage.size();
	resizeImage(&loadedImage, newSize);
	image = loadedImage;
	this->resize(image.size());
	this->setMinimumSize(image.size());
	modified = false;
	update();
	return true;
}

bool PaintWidget::newImage(int x, int y)
{
	QImage loadedImage(x,y,QImage::Format_RGB32);
	loadedImage.fill(qRgb(255, 255, 255));
	QSize newSize = loadedImage.size();
	resizeImage(&loadedImage, newSize);
	image = loadedImage;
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
	cout << "RESET" << endl;
}

void PaintWidget::clearImage()
{
	image.fill(qRgb(255, 255, 255));
	modified = true;
	update();
}

void PaintWidget::mousePressEvent(QMouseEvent *event)
{
	
	if (event->button() == Qt::LeftButton) {
		lastPoint = event->pos();
		//painting = true;
		std::cout << lastPoint.x() << " a OBJ " << lastPoint.y() << endl;
	//	int index = lastPoint.x() * image.width() + lastPoint.y();
	//	std::cout << index << endl;
		o_indexy.push_back(lastPoint);
		/*QPoint sused = lastPoint;
		sused.setX(lastPoint.x() - 1);
		o_indexy.push_back(sused);
		sused.setX(lastPoint.x() + 1);
		o_indexy.push_back(sused);
		sused.setY(lastPoint.y() + 1);
		o_indexy.push_back(sused);
		sused.setY(lastPoint.y() - 1);
		o_indexy.push_back(sused);
		sused.setY(lastPoint.y() - 1);
		sused.setX(lastPoint.x() - 1);
		o_indexy.push_back(sused);
		sused.setY(lastPoint.y() - 1);
		sused.setX(lastPoint.x() + 1);
		o_indexy.push_back(sused);
		sused.setY(lastPoint.y() + 1);
		sused.setX(lastPoint.x() - 1);
		o_indexy.push_back(sused);
		sused.setY(lastPoint.y() + 1);
		sused.setX(lastPoint.x() + 1);
		o_indexy.push_back(sused);*/

	}
	if (event->button() == Qt::RightButton) {
		lastPoint = event->pos();
		std::cout << lastPoint.x() << " a " << lastPoint.y() << endl;
	//	int index = lastPoint.x() * image.width() + lastPoint.y();
		//std::cout << index << endl;
		b_indexy.push_back(lastPoint);
		/*QPoint sused = lastPoint;
		sused.setX(lastPoint.x() - 1);
		b_indexy.push_back(sused);
		sused.setX(lastPoint.x() + 1);
		b_indexy.push_back(sused);
		sused.setY(lastPoint.y() + 1);
		b_indexy.push_back(sused);
		sused.setY(lastPoint.y() - 1);
		b_indexy.push_back(sused);
		sused.setY(lastPoint.y() - 1);
		sused.setX(lastPoint.x() - 1);
		b_indexy.push_back(sused);
		sused.setY(lastPoint.y() - 1);
		sused.setX(lastPoint.x() + 1);
		b_indexy.push_back(sused);
		sused.setY(lastPoint.y() + 1);
		sused.setX(lastPoint.x() - 1);
		b_indexy.push_back(sused);
		sused.setY(lastPoint.y() + 1);
		sused.setX(lastPoint.x() + 1);
		b_indexy.push_back(sused);*/
	}
}

void PaintWidget::mouseDoubleClickEvent(QMouseEvent *event)
{

}

void PaintWidget::mouseMoveEvent(QMouseEvent *event)
{
	if ((event->buttons() & Qt::LeftButton) && painting)
		drawLineTo(event->pos());
}

void PaintWidget::mouseReleaseEvent(QMouseEvent *event)
{
	if (event->button() == Qt::LeftButton && painting) {
		//drawLineTo(event->pos());
		//painting = false;
	}
}

void PaintWidget::paintEvent(QPaintEvent *event)
{
	QPainter painter(this);
	QRect dirtyRect = event->rect();
	painter.drawImage(dirtyRect, image, dirtyRect);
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
	//-----Prevod na graf-----//
	int M; //maximalna hodnota celeho obrazku
	int D; //rozdiel max a min hodnoty obrazka
	double lambda = ui->doubleSpinBox->value(); //vahova konstanta
	int Oavr; //priemerna hodnota objektovycg pixelo
	int Bavr; //priemerna hodnora background pixel
	int rozmer_x = image.width();
	int rozmer_y = image.height();
	cout << rozmer_x << " a " << rozmer_y << endl;
	if (!image.isGrayscale())
	{
		cout << "NENI GREYSCALE" << endl;
		return;
	}
	/*if (o_indexy.isEmpty() || b_indexy.isEmpty())
	{
		cout << "NENI SU OBJEKT ALEBO BACKGROUND PIXELY" << endl;
		return;
	}*/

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
			int index = pracovny.rataj_index(i,j);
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

	std::cout << "primer objekt pixelov: " << Oavr << endl;
	std::cout << "primer background pixelov: " << Bavr << endl;

	//--Vytvorenie hran--//
	int infinitum = 10000;

	//s-linky

	for (int i = 0; i < pixely.size(); i++)
	{
		pracovny.nastav_s(i, lambda * (M - abs(Oavr - pixely[i])));


	}
	for (int i = 0; i < o_indexy.size(); i++)
	{
		int in = pracovny.rataj_index(o_indexy[i].x(), o_indexy[i].y());
		pracovny.nastav_s(in, infinitum);
		//std::cout << "objekt s index: " << in << endl;
	}
	for (int i = 0; i < b_indexy.size(); i++)
	{

		int in = pracovny.rataj_index(b_indexy[i].x(), b_indexy[i].y());
		pracovny.nastav_s(in, 0);
		//	std::cout << "background s index: " << in << endl;
	}
	//s-linky koniec




	//t-linky


	for (int i = 0; i < pixely.size(); i++)
	{


		pracovny.nastav_t(i, lambda * (M - abs(Bavr - pixely[i])));

	}
	for (int i = 0; i < o_indexy.size(); i++)
	{

		int in = pracovny.rataj_index(o_indexy[i].x(), o_indexy[i].y());
		pracovny.nastav_t(in, 0);
		//std::cout << "objekt t index: " << in << endl;
	}
	for (int i = 0; i < b_indexy.size(); i++)
	{

		int in = pracovny.rataj_index(b_indexy[i].x(), b_indexy[i].y());
		pracovny.nastav_t(in, infinitum);
		//std::cout << "background t index: " << in << endl;
	}
	//t-linky koniec



	//n-linky
	//pracovny.vypis_s_a_t();

	for (int i = 0; i < pixely.size(); i++)
	{

		int isused = pracovny.najdi_n_suseda(i, 0);
		if (isused > -1)
		{
			pracovny.nastav_n_vertikalne(i, D - abs(pixely[i] - pixely[isused]));
		}

		int isused_hor = pracovny.najdi_n_suseda(i, 1);
		if (isused_hor > -1)
		{
			pracovny.nastav_n_horizontalne(i, D - abs(pixely[i] - pixely[isused_hor]));
		}

	}

	//pracovny.vypis_n();


	//n-linky koniec

	//--Koniec Tvorby hran--//
	//vector<int> s_linky_kapacita;
	//vector<int> t_linky_kapacita;

	//QVector<int> indexy_vrcholy;
	//vector<int> indexy_vrcholy;
	vector<int> predosle_vrcholy;
	//QVector<int> odkial_vrcholy;

	QVector<int> odkial_vrcholy;
	QVector<int> indexy_vrcholy;

	/************************************************************************************************


	HLADANIE


	**********************************************************************************************/


	//int pocitadlo = 0;
	

	/*naplnenie s a t dlzka 2*/
	for (int i = 0; i < pracovny.pocet_vrcholov();i++)
	{
		int value_s = pracovny.hodnota_s(i);
		int value_t = pracovny.hodnota_t(i);
		//int rezerva = abs(value_s - value_t);
		//std::cout << "hodnota s : " << value_s << " hodnota t: " << value_t << " rezerva: "  << rezerva << endl;
		//std::cout << "hodnota s : " << value_s << " hodnota t: " << value_t << endl;
		
		if (value_s > 0 && value_t > 0)
		{
			
			/*
			pracovny.nastav_s(i, pracovny.hodnota_s(i) - rezerva);
			pracovny.nastav_t(i, pracovny.hodnota_t(i) - rezerva);*/
			if (value_t > value_s)
			{
				pracovny.nastav_s(i, 0);
				pracovny.nastav_t(i, value_t - value_s);
			}
			else if (value_t < value_s)
			{
				pracovny.nastav_s(i, value_s - value_t);
				pracovny.nastav_t(i, 0);
			}
			else if (value_t == value_s)
			{
				pracovny.nastav_s(i, 0);
				pracovny.nastav_t(i, 0);
			}
		//	std::cout << "PO hodnota s : " << pracovny.hodnota_s(i) << " hodnota t: " << pracovny.hodnota_t(i) << endl;
		}

	}
	std::cout << "DOKONCENIE HRAN O DLZKE 2" << endl;
	
	

	indexy_vrcholy.clear();
	odkial_vrcholy.clear();
	
	//QQueue<int> indexs;
	//QQueue<int> froms;
	//QQueue<vrcholy> vrcholy_fronta;

	QVector<bool> najdene;
	najdene.resize(pracovny.pocet_vrcholov());
	for (int index = 0; index < najdene.size(); index++)
	{
		najdene[index] = false;
	}
	
	//QVector<int> prve_hladane;
	//prve_hladane.clear();
	//vrcholy work;
	for (int i = 0; i < pracovny.pocet_vrcholov(); i++)
	{
		if (pracovny.hodnota_s(i) > 0)
		{
			indexy_vrcholy.push_back(i);
			odkial_vrcholy.push_back(-1);

			//indexs.enqueue(i);
			najdene[i] = true;
			//froms.enqueue(-1);
		}

	}
	//prve_hladane.clear();
	//prve_hladane = indexy_vrcholy;
	if (ui->prepinac->isChecked())
	{
		
		//pokus o hrany dlzky 3
		/*for (int i = 0; i < indexy_vrcholy.size(); i++)
		{
			int akt = indexy_vrcholy[i];
			for (int d = 0; d < 4; d++)
			{
				int isused = pracovny.najdi_n_suseda_skapacitou(indexy_vrcholy[i], d);
				if (isused > -1)
				{
					if (pracovny.hodnota_t(isused) > 0)
					{
						int min = pracovny.hodnota_s(akt);
						if (min > pracovny.kapacita_n_susedov(akt, isused))
						{

							min = pracovny.kapacita_n_susedov(akt, isused);
						}
						if (min > pracovny.hodnota_t(isused))
						{
							min = pracovny.kapacita_n_susedov(akt, isused);
						}
						cout << i << " jeho " << akt << " a " << isused << " a kapacita " << pracovny.kapacita_n_susedov(akt, isused) << endl;
						pracovny.nastav_s(akt, (pracovny.hodnota_s(akt) - min));
						pracovny.nastav_t(isused, (pracovny.hodnota_t(isused) - min));
						pracovny.nastav_kapacita_n_susedov(akt, isused, (-1 *min));

					}
				}
			}
		}
		indexy_vrcholy.clear();
		odkial_vrcholy.clear();
		for (int index = 0; index < najdene.size(); index++)
		{
			najdene[index] = false;
		}


		for (int i = 0; i < pracovny.pocet_vrcholov(); i++)
		{
			if (pracovny.hodnota_s(i) > 0)
			{
				indexy_vrcholy.push_back(i);
				odkial_vrcholy.push_back(-1);
				najdene[i] = true;
			}

		}*/
		//koniec hran dlzky 3


		bool uspech = true;
		while (uspech)
		{
			QVector<int> cesta;
			cesta.clear();
			uspech = false;
			int isused = -1;
			for (int i = 0; i < indexy_vrcholy.size(); i++)
			{
				if (pracovny.hodnota_t(indexy_vrcholy[i]) < 1)
				{
					for (int d = 0; d < 4; d++)
					{
						isused = pracovny.najdi_n_suseda_skapacitou(indexy_vrcholy[i], d);
						if (isused > -1 )
						{
							//if (indexy_vrcholy.contains(isused) == false) 
							if(najdene[isused] == false){
								indexy_vrcholy.push_back(isused);
								odkial_vrcholy.push_back(indexy_vrcholy[i]);
								najdene[isused] = true;
							}

						}
					}/*
					QVector<int> susedia;
					susedia.clear();
					susedia = pracovny.najdi_susedov_skapacitou(indexy_vrcholy[i]);
					//cout << "najdeny susedia v pocte: " << susedia.size() << endl;
					for (int d = 0; d < susedia.size(); d++)
					{
						//cout << susedia[d] << "\t";
						if (najdene[susedia[d]] == false) {
							indexy_vrcholy.push_back(susedia[d]);
							odkial_vrcholy.push_back(indexy_vrcholy[i]);
							najdene[susedia[d]] = true;
						}
					}*/
				}
				else
				{
					//cout << "mam T " << endl;
					//odkial_vrcholy.push_back(indexy_vrcholy[i]);
					cesta.push_back(indexy_vrcholy[i]);
					uspech = true;
					break;
				}
			}
			if (uspech)
			{
				//cout << "NAJDENE" << endl;
				while (cesta.back() != -1)
				{
					//if (!(indexy_vrcholy.contains(cesta.back())))
					//{
					int iod = indexy_vrcholy.indexOf(cesta.back());
					cesta.push_back(odkial_vrcholy[iod]);
					//}
				}
				cesta.pop_back();
				vector<int> rezervy;
				rezervy.clear();

				rezervy.push_back(pracovny.hodnota_s(cesta.back()));
				rezervy.push_back(pracovny.hodnota_t(cesta.front()));
				for (int i = 0; i < cesta.size() - 1; i++)
				{
					rezervy.push_back(pracovny.kapacita_n_susedov(cesta[i], cesta[i + 1]));
				}
				int rezerva_minimum = rezervy[0];
				for (int i = 1; i < rezervy.size(); i++)
				{
					if (rezervy[i] < rezerva_minimum)
					{
						rezerva_minimum = rezervy[i];
					}

				}
				pracovny.nastav_s(cesta.back(), (pracovny.hodnota_s(cesta.back()) - rezerva_minimum));
				pracovny.nastav_t(cesta.front(), (pracovny.hodnota_t(cesta.front()) - rezerva_minimum));
				for (int i = 0; i < cesta.size() - 1; i++)
				{

					cout << i << " jeho " << cesta[i] << " a " << cesta[i + 1] << " a kapacita " << pracovny.kapacita_n_susedov(cesta[i], cesta[i + 1]) << endl;
					pracovny.nastav_kapacita_n_susedov(cesta[i], cesta[i + 1], (-1 * rezerva_minimum));
					if (pracovny.kapacita_n_susedov(cesta[i], cesta[i + 1]) == 0)	return;
					
				}


			}
			
			indexy_vrcholy.clear();
			odkial_vrcholy.clear();
			for (int index = 0; index < najdene.size(); index++)
			{
				najdene[index] = false;
			}
			
			for (int i = 0; i < pracovny.pocet_vrcholov(); i++)
			//for (int i = 0; i < prve_hladane.size(); i++)
			{
				if (pracovny.hodnota_s(i) > 0)
				//if (pracovny.hodnota_s(prve_hladane[i]) > 0)
				{
					indexy_vrcholy.push_back(i);
					//indexy_vrcholy.push_back(prve_hladane[i]);
					odkial_vrcholy.push_back(-1);
					najdene[i] = true;
				}

			}
			//prve_hladane.clear();
			//prve_hladane = indexy_vrcholy;
			if (indexy_vrcholy.size() < 1)
			{
				uspech = false;
			}



			}
		
	}



	std::cout << "ZAPIS" << endl;
	for (int i = 0; i < rozmer_x; i++)
	{
		for (int j = 0; j < rozmer_y; j++)
		{
			farba_tmp.setRed(0);
			farba_tmp.setGreen(200);
			farba_tmp.setBlue(0);

			image.setPixelColor(i, j, farba_tmp);
		}
	}

	for (int k = 0; k < indexy_vrcholy.size(); k++)
	{
		QPoint bod = pracovny.daj_bod(indexy_vrcholy[k]);
		farba_tmp.setRed(255);
		farba_tmp.setGreen(255);
		farba_tmp.setBlue(255);

		image.setPixelColor(bod.x(), bod.y(), farba_tmp);
		

	}
	
	update();




	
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
			cout << i << " a " << j << " ma index: " << pracovny.rataj_index(i,j) << endl;
		}
			
	}
	cout << endl << "PO PREVODE SPAT" << endl;
	for (int i = 0; i < size; i++)
	{
		QPoint bod = pracovny.daj_bod(i);
		cout << i << " index ma suradnice: " << bod.x() << " a " << bod.y() << endl;
		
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
		pracovny.nastav_n_vertikalne(i, 5);
		pracovny.nastav_n_horizontalne(i, 5);
	}
	
	pracovny.nastav_n_vertikalne(1, 5);
	pracovny.nastav_n_horizontalne(1, 5);
		for (int j = 0; j < rozmer_y; j++)
			for (int i = 0; i < rozmer_x; i++)
		{
			{
				int in = pracovny.rataj_index(i,j);
				cout <<i << " a " << j << "\t" << in << " sused hore: " << pracovny.najdi_n_suseda(in, 0);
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

