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
	segmentacia_bola = false;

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

	std::cout << "RESET" << endl;
}

void PaintWidget::clearImage()
{
	image.fill(qRgb(255, 255, 255));
	modified = true;
	update();
}

void PaintWidget::mousePressEvent(QMouseEvent *event)
{
	lastPoint = event->pos();
	if (lastPoint.x() > image.width() || lastPoint.y() > image.height())
	{
		QMessageBox varovanie;
		varovanie.setText("Zvoleny bod je mimo oblast patriacu obrazovym datam.");
		varovanie.setWindowTitle("Varovanie");
		varovanie.exec();
		return;
	}

	for (int j = 0; j < o_indexy.size(); j++)
	{
		if (o_indexy[j] == lastPoint)
		{
			QMessageBox varovanie;
			varovanie.setText("Zvoleny bod je uz zvoleny ako bod patriaci casti objektu, vyberte iny bod prosim");
			varovanie.setWindowTitle("Varovanie");
			varovanie.exec();
			return;
		}
	}
	for (int j = 0; j < b_indexy.size(); j++)
	{
		if (b_indexy[j] == lastPoint)
		{
			QMessageBox varovanie;
			varovanie.setText("Zvoleny bod je uz zvoleny ako bod patriaci casti pozadia, vyberte iny bod prosim");
			varovanie.setWindowTitle("Varovanie");
			varovanie.exec();
			return;
		}
	}

	if (event->button() == Qt::LeftButton) {
		//lastPoint = event->pos();
		//painting = true;
		std::cout << lastPoint.x() << " a OBJ " << lastPoint.y() << endl;
		
		
		o_indexy.push_back(lastPoint);
		int pocet = o_indexy.size();
		ui->objekt_pocet->setNum(pocet);
		

	}
	if (event->button() == Qt::RightButton) {
		//lastPoint = event->pos();
		std::cout << lastPoint.x() << " a " << lastPoint.y() << endl;
	//	int index = lastPoint.x() * image.width() + lastPoint.y();
		//std::cout << index << endl;
		b_indexy.push_back(lastPoint);
		int pocet = b_indexy.size();
		ui->pozadie_pocet->setNum(pocet);
		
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
	segmentacia_bola = true;
	int chyba = preved_obrazok_na_graf();
	if (chyba != 0)
	{
		return;
	}
		
	//vector<int> s_linky_kapacita;
	//vector<int> t_linky_kapacita;

	//QVector<int> indexy_vrcholy;
	//vector<int> indexy_vrcholy;
	vector<int> predosle_vrcholy;
	//QVector<int> odkial_vrcholy;

	QVector<int> odkial_vrcholy;
	

	//************************************************************************************************
	//
	//
	//HLADANIE
	//
	//
	//**********************************************************************************************/


	//int pocitadlo = 0;
	

	/*naplnenie s a t dlzka 2*/
	for (int i = 0; i < pracovny.pocet_vrcholov();i++)
	{
		int value_s = pracovny.daj_kapacita_s(i);
		int value_t = pracovny.daj_kapacita_t(i);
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
				pracovny.nastav_kapacita_s(i, 0);
				pracovny.nastav_kapacita_t(i, value_t - value_s);
			}
			else if (value_t < value_s)
			{
				pracovny.nastav_kapacita_s(i, value_s - value_t);
				pracovny.nastav_kapacita_t(i, 0);
			}
			else if (value_t == value_s)
			{
				pracovny.nastav_kapacita_s(i, 0);
				pracovny.nastav_kapacita_t(i, 0);
			}
		//	std::cout << "PO hodnota s : " << pracovny.hodnota_s(i) << " hodnota t: " << pracovny.hodnota_t(i) << endl;
		}

	}
	std::cout << "DOKONCENIE HRAN O DLZKE 2" << endl;
	
	

	indexy_vrcholy.clear();
	odkial_vrcholy.clear();
	
	QQueue<int> indexs;
	//QQueue<int> froms;

	
	najdene.resize(pracovny.pocet_vrcholov());
	for (int index = 0; index < najdene.size(); index++)
	{
		najdene[index] = false;
	}
	
	for (int i = 0; i < pracovny.pocet_vrcholov(); i++)
	{
		if (pracovny.daj_kapacita_s(i) > 0)
		{
			indexy_vrcholy.push_back(i);
			odkial_vrcholy.push_back(-1);

			indexs.enqueue(i);
			najdene[i] = true;
			//froms.enqueue(-1);
		}

	}

	
		
	

		bool uspech = true;
		QVector<int> indexy_froms;
		QVector<int> odkial_froms;
		QVector<bool> najdene_froms;
		indexy_froms = indexy_vrcholy;
		odkial_froms = odkial_vrcholy;
		najdene_froms = najdene;
		

		QProgressDialog pracujuce_okno("Segmentujem...", "Zastav segmentaciu", 0, indexy_vrcholy.size(), this);
		pracujuce_okno.setWindowTitle("Segmentacia obrazu");
		pracujuce_okno.show();
		pracujuce_okno.setWindowModality(Qt::WindowModal);
		int pred = indexy_vrcholy.size();
		int iter = 0;
		while (uspech)
		{
						/*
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
			indexy_vrcholy = indexy_froms;
			odkial_vrcholy = odkial_froms;
			najdene = najdene_froms;
			if (indexy_vrcholy.size() < 1)
			{
				uspech = false;
			}
			int uu = 1;
			std::cout << "prvok i" << uu << " " << indexy_vrcholy[uu] << " " << indexy_froms[uu] << " indexy vrholy size: " << indexy_vrcholy.size() << endl;
			
			iter++;
			QApplication::processEvents();
			if (pracujuce_okno.wasCanceled())
				break;
			pracujuce_okno.setValue(iter);
			pracujuce_okno.setLabelText("Segmentujem... Pocet hotovych iteracii: " + QString::number(iter));

			QVector<int> cesta;
			int index_cestys;
			cesta.clear();
			uspech = false;
			int isused = -1;
			for (int i = 0; i < indexy_vrcholy.size(); i++)
			{
				//cout << "kapacita : " << indexy_vrcholy[i] << " "<< pracovny.hodnota_t(indexy_vrcholy[i]) << endl;
				if (pracovny.daj_kapacita_t(indexy_vrcholy[i]) < 1)
				{
					for (int d = 0; d < 4; d++)
					{
						isused = pracovny.najdi_n_suseda_skapacitou(indexy_vrcholy[i], d);
						if (isused > -1)
						{
							if (najdene[isused] == false) {
								indexy_vrcholy.push_back(isused);
								odkial_vrcholy.push_back(indexy_vrcholy[i]);
								najdene[isused] = true;
							}

						}
					}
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

					index_cestys = cesta.back();
					rezervy.push_back(pracovny.daj_kapacita_s(cesta.back()));
					rezervy.push_back(pracovny.daj_kapacita_t(cesta.front()));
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
					pracovny.nastav_kapacita_s(cesta.back(), (pracovny.daj_kapacita_s(cesta.back()) - rezerva_minimum));
					pracovny.nastav_kapacita_t(cesta.front(), (pracovny.daj_kapacita_t(cesta.front()) - rezerva_minimum));
					for (int i = 0; i < cesta.size() - 1; i++)
					{

						//cout << i << " jeho " << cesta[i] << " a " << cesta[i + 1] << " a kapacita " << pracovny.kapacita_n_susedov(cesta[i], cesta[i + 1]) << endl;
						pracovny.nastav_kapacita_n_susedov(cesta[i], cesta[i + 1], (-1 * rezerva_minimum));

					}


				}
			
			
			if (pracovny.daj_kapacita_s(index_cestys) <= 0)
			{
				int i = indexy_froms.indexOf(index_cestys);
				//for (int i = 0; i < indexy_froms.size(); i++)
				//{
					
					//if (indexy_froms[i] == index_cestys) 
					//{ 
						//cout << "nas i cko: " << i << " do " << indexy_froms.size() << " velkost skade: " << odkial_froms.size() << " najdene velkost: " << najdene_froms.size() << endl;
						najdene_froms[indexy_froms[i]] = false;
						indexy_froms.remove(i);
						odkial_froms.remove(i);
						//cout << "MAZEM:  " <<indexy_froms[i] << "  na   "<< i  << endl;
						//break;
					//}
				//}
			}
			
		}//koniec while
		
		
	
	for (int i = 0; i < indexy_vrcholy.size(); i++)
	{
		for (int d = 0; d < 4; d++)
		{
			int isused = pracovny.najdi_n_suseda_skapacitou(indexy_vrcholy[i], d);
			if (isused > -1)
			{
				if (najdene[isused] == false)
				{
					indexy_vrcholy.push_back(isused);
					najdene[isused] = true;
				}
			}
		}
	}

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
	segmentacia_bola = true;
	int s_vyska = ui->spinBox->value();

	int chyba = preved_obrazok_na_graf();
	if (chyba != 0)
	{
		return;
	}

	//************************************************************************************************
	//HLADANIE
	//*********************************************************************************************
	/*QProgressDialog pracujuce_okno("Segmentujem...", "Zrus segmentaciu", 0, pracovny.pocet_vrcholov(), this);;
	//pracujuce_okno.setLabelText("Segmentujem");
	//pracujuce_okno.setWindowTitle("SGMENTATION ON PROGRESS");
	pracujuce_okno.show();
	pracujuce_okno.setWindowModality(Qt::WindowModal);*/
	
	/*QMessageBox okno;
	okno.setText("Pocet zostavajucich bodov je : ");
	okno.setVisible(TRUE);
	system("pause");*/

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

	//QVector<bool> najdene;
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
	//QVector<int> indexy_vrcholy;
	indexy_vrcholy.clear();
	odkial_vrcholy.clear();

	bool existuje_nadbytok = true;

	QProgressDialog pracujuce_okno("Segmentujem...", "Zastav segmentaciu", 0, indexy_nadbytkov.size(), this);
	pracujuce_okno.setWindowTitle("Segmentacia obrazu");
	pracujuce_okno.show();
	pracujuce_okno.setWindowModality(Qt::WindowModal); 

	int pred = indexy_nadbytkov.size();
	
			//for (int k = 0; k < indexy_nadbytkov.size(); k++)
			while(!indexy_nadbytkov.isEmpty())
			{
				QApplication::processEvents();
				if (pracujuce_okno.wasCanceled())
					break;
				//int index = nadbytok[indexy_nadbytkov[k]];
				int index = indexy_nadbytkov.dequeue();

				std::cout << "BEz. " << index << " a pocet " << indexy_nadbytkov.size() << endl;
				pracujuce_okno.setValue(pred - indexy_nadbytkov.size());
				//pracujuce_okno.show();
				/*okno.setText("Pocet zostavajucich bodov je : 20");
				okno.open();*/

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
								if (najdene[sused] == false && vyska[sused] < s_vyska)
								{
									//indexy_nadbytkov.push_back(sused);
									indexy_nadbytkov.enqueue(sused);
									najdene[sused] = true;
								}
								no_push = false;
							}
						}
							
					}/*koniec testu na susedov*/
					 //susedia s
					/*test na susedov s*/
					if (vyska[index] > s_vyska)
					//if (vyska[index] > pracovny.pocet_vrcholov())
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
											if (najdene[sused] == false && vyska[sused] < s_vyska)
											{
												//indexy_nadbytkov.push_back(sused);
												indexy_nadbytkov.enqueue(sused);
												najdene[sused] = true;
											}
											no_push = false;
										}
									}
								}
							}
						//najdene[index] = false;

						}/*koniec testu na susedov s*/
					
					
					



					if (no_push)
					{
						//vyska[index] = vyska[index] + pracovny.pocet_vrcholov() / 5;
						/*int min_height = 10*pracovny.pocet_vrcholov();
						for (int d = -2; d < 4; d++)
						{
							int sused = pracovny.najdi_suseda_rezerva_smer(index, d);
							if (sused == pracovny.pocet_vrcholov() + 1)
							{
								min_height = min(min_height, pracovny.pocet_vrcholov());
								vyska[index] = min_height + 1;
							}
							else if (sused == -10)
							{
								min_height = min(min_height, 0);
								vyska[index] = min_height + 1;
							}
							else if (sused > -1 && d > -1)
							{
								min_height = min(min_height, vyska[sused]);
								vyska[index] = min_height + 1;
							}
							
						}*/
					vyska[index]++;
					}
				
				}
				najdene[index] = false;
				//indexy_nadbytkov.pop_front();
				/*int max_vyska = 0;
				for (int i = 0; i < indexy_nadbytkov.size(); i++)
				{
					if (vyska[indexy_nadbytkov[i]] > vyska[max_vyska])
					{
						indexy_nadbytkov.swap(i, 0);
						max_vyska = i;
					}
				}*/
					
			}//koniec lezenia fifa
	
	
	for (int i = 0; i < pracovny.pocet_vrcholov(); i++)
	{
		najdene[i] = false;
	}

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
	int infinitum = INT_MAX;
	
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
	int infinitum = INT_MAX;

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

