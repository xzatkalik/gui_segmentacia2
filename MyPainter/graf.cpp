#include "graf.h"

using namespace std;



QPoint graf::daj_bod(int index)
{
	QPoint tmp;
	/*tmp.setX(index / yy);
	tmp.setY(index % yy);*/
	tmp.setX(index % xx);
	tmp.setY(index / xx);
	return tmp;
}

int graf::pocet_vrcholov()
{
	return pv;
}

int graf::rataj_index(int x, int y)
{
	//return (x * yy) + y; //toto je usporiadanie cislovania od hora dolu
	return (y * xx) + x; // cislovanie s lava do prava
}

void graf::vytvor(int rozmer_x, int rozmer_y, int pocet)
{
	pv = pocet;
	xx = rozmer_x;
	yy = rozmer_y;

	kapacity_s.resize(pocet);
	kapacity_t.resize(pocet);

	kapacity_n_horizontalne.resize(pocet);
	kapacity_n_vertikalne.resize(pocet);

	for (int i = 0; i < pocet; i++)
	{
		kapacity_s[i] = 0;
		kapacity_t[i] = 0;
		kapacity_n_horizontalne[i] = 0;
		kapacity_n_vertikalne[i] = 0;

	}
}

void graf::nastav_s(int index, int value)
{
	kapacity_s[index] = value;
}

void graf::nastav_t(int index, int value)
{
	kapacity_t[index] = value;
}

void graf::nastav_s(int x, int y, int value)
{
	int index =rataj_index(x,y);
	kapacity_s[index] = value;
}

void graf::nastav_t(int x, int y, int value)
{
	int index = rataj_index(x, y);
	kapacity_t[index] = value;
}

int graf::hodnota_s(int index)
{
	if (index < 0) return -1;
	return kapacity_s[index];
}

int graf::hodnota_t(int index)
{
	if (index < 0) return -1;
	return kapacity_t[index];
}

void graf::nastav_n_horizontalne(int index, int value)
{

	if (najdi_n_suseda(index, 1) > -1)
	{
		kapacity_n_horizontalne[index] = value;
		return;
	}
	else
	{
		kapacity_n_horizontalne[index] = 0;
		return;
	}
//	kapacity_n_horizontalne[index] = value;
}

void graf::nastav_n_vertikalne(int index, int value)
{
	if (najdi_n_suseda(index, 0) > -1)
	{
		kapacity_n_vertikalne[index] = value;
		return;
	}
	else 
	{
		kapacity_n_vertikalne[index] = 0;
		return;
	}
}

int graf::najdi_n_suseda(int index, int smer)
{
	QPoint tmp = daj_bod(index);
	switch (smer)
	{
	case 0:
	{
		tmp.setY(tmp.y() - 1);
		if (tmp.y() >= 0 && tmp.y() < yy)
			return rataj_index(tmp.x(), tmp.y());
		else
			return -1;
	}
	case 1:
	{
		tmp.setX(tmp.x() + 1);
		if (tmp.x() >= 0 && tmp.x() < xx)
			return rataj_index(tmp.x(), tmp.y());
		else
			return -1;
	}
	case 2:
	{
		tmp.setY(tmp.y() + 1);
		if (tmp.y() >= 0 && tmp.y() < yy)
			return rataj_index(tmp.x(), tmp.y());
		else
			return -1;
	}
	case 3:
	{
		tmp.setX(tmp.x() - 1);
		if (tmp.x() >= 0 && tmp.x() < xx)
			return rataj_index(tmp.x(), tmp.y());
		else
			return -1;
	}
	default:
		break;
	}
return -1;

	
	/*
	int j = index / xx;
	if (smer == 0) // horny pixel
	{
		if (index+ xx < pv)
		{
			return index + xx;
			
		}
		else
		{
			return -1;
		}
	}
	else if (smer == 1) //pravy
	{
		if (index + 1 < (j+1)*xx)
		{
			return index + 1;

		}
		else
		{
			return -1;
		}
	}
	else if (smer == 2)//dolny
	{
		if (index - xx >= 0 )
		{
			return index - xx;

		}
		else
		{
			return -1;
		}
	}
	else if(smer==3)
	{
		if (index - 1 >= j*xx)
		{
			return index - 1;

		}
		else
		{
			return -1;
		}
	}*/
	
}

int graf::najdi_n_suseda_skapacitou(int index, int smer)
{
	if(index < 0) return -1;
	int sused = najdi_n_suseda(index, smer);
	if (sused > -1)
	{
		switch (smer)
		{
		case 0:
		{
			if (kapacity_n_vertikalne[index] > 0)
				return sused;
			else
				return -1;
		}
		case 1:
		{
			if (kapacity_n_horizontalne[index] > 0)
				return sused;
			else
				return -1;
		}
		case 2:
		{
			if (kapacity_n_vertikalne[sused] > 0)
				return sused;
			else
				return -1;
		}
		case 3:
		{
			if (kapacity_n_horizontalne[sused] > 0)
				return sused;
			else
				return -1;
		}
		default:
			break;
		}
	}
	return -1;

}

int graf::najdi_n_kapacita(int index, int smer)
{
	//int sused = najdi_n_suseda(index, smer);
	
	int sused = najdi_n_suseda_skapacitou(index, smer);
	if (sused > -1)
	{
		switch (smer)
		{
		case 0:
			return 	kapacity_n_vertikalne[index];
		case 1:
			return 	kapacity_n_horizontalne[index];
		case 2:
			return 	kapacity_n_vertikalne[sused];
		case 3:
			return 	kapacity_n_horizontalne[sused];
		default:
			break;
		}
	}
	return 0;
}

int graf::kapacita_n_susedov(int index, int sused)
{
	if (index == sused)
	{
		//cout << "PROBLEM ==";
		return 0;
	}
	if (0 > index || pv < index || 0 > sused || pv < sused)
	{
		//cout << "mimo interval";
		return 0;
	}
	if (abs(index - sused) == 1)
	{
		if (index < sused)
		{
			//return kapacity_n_vertikalne[index];
			return najdi_n_kapacita(index, 1);
		}
		else
		{
			return najdi_n_kapacita(sused, 1);
			//return kapacity_n_vertikalne[sused];
		}
	}
	else
		if (abs(index - sused) > 1)
		{
			if (index < sused)
			{
				//return kapacity_n_horizontalne[index];
				return najdi_n_kapacita(index, 2);
				
			}
			else
			{
				//return kapacity_n_horizontalne[sused];
				return najdi_n_kapacita(sused, 2);
			}

		}
		else
		{
			//cout << "PROBLEM"<<endl;
			return 0;
		}

	/*

	int dolne = index;
	int horne = sused;

	if (index > sused)
	{
	 dolne = sused;
	 horne = index;
	}

	if (najdi_n_suseda_skapacitou(dolne, 2) == horne)
	{
		//return najdi_n_kapacita(dolne, 0);
		return kapacity_n_horizontalne[dolne];
	}
	else if (najdi_n_suseda_skapacitou(dolne, 1) == horne)
	{
		//return najdi_n_kapacita(dolne, 1);
		return kapacity_n_vertikalne[dolne];
	}
	else 
	{
		std::cout << "FAIL V HLADANI SUSEDOV S KAPACITAMI!!!!!!!!!!!!!!!" << endl;
		return 0;
	}*/
}

void graf::nastav_kapacita_n_susedov(int index, int sused, int value)
{
	
	if (najdi_n_suseda(index, 0) == sused)
	{
		//return kapacity_n_vertikalne(index, 0);
		 kapacity_n_vertikalne[index] += value;
	}
	else if (najdi_n_suseda(index, 1) == sused)
	{
		//return najdi_n_kapacita(index, 1);
		kapacity_n_horizontalne[index] += value;
	}
	else if (najdi_n_suseda(index, 2) == sused)
	{
		//return najdi_n_kapacita(dolne, 1);
		kapacity_n_vertikalne[sused] += value;
	}
	else if (najdi_n_suseda(index, 3) == sused)
	{
		//return najdi_n_kapacita(dolne, 1);
		kapacity_n_horizontalne[sused] += value;
	}
	else
	{
		std::cout << "FAIL V HLADANI SUSEDOV S KAPACITAMI!!!!!!!!!!!!!!!" << endl;

	}

	/*int dolne = index;
	int horne = sused;

	if (index > sused)
	{
		dolne = sused;
		horne = index;
	}

	if (najdi_n_suseda_skapacitou(dolne, 0) == horne)
	{
		//return najdi_n_kapacita(dolne, 0);
		kapacity_n_horizontalne[dolne] += value;
	}
	else if (najdi_n_suseda_skapacitou(dolne, 1) == horne)
	{
		//return najdi_n_kapacita(dolne, 1);
		kapacity_n_vertikalne[dolne] += value;
	}
	else
	{
		std::cout << "FAIL V HLADANI SUSEDOV S KAPACITAMI!!!!!!!!!!!!!!!" << endl;
		
	}*/
}




void graf::nastav_n_vsmere(int index, int smer, int value)
{
	int sused = najdi_n_suseda(index, smer);
	if (sused > -1)
	{
		switch (smer)
		{
		case 0:
		{
			kapacity_n_vertikalne[index] += value;
			return;
		}
		case 1:
		{
			kapacity_n_horizontalne[index] += value;
			return;
		}
		case 2:
		{
			kapacity_n_vertikalne[sused] += value;
			return;
		}
		case 3:
		{
			kapacity_n_horizontalne[sused] += value;
			return;
		}
		default:
			break;
		}
	}
	return;
	
}

QVector<int> graf::najdi_susedov_skapacitou(int index)
{
	QVector<int> vysledok;
	vysledok.clear();
	if (index < 0) return vysledok;
	int sused = najdi_n_suseda(index, 0);
	if (sused > -1)
	{
		if (kapacity_n_vertikalne[index] > 0)
			vysledok.push_back(sused);
	}
	sused = najdi_n_suseda(index, 1);
	if (sused > -1)
	{
		if (kapacity_n_horizontalne[index] > 0)
			vysledok.push_back(sused);
	}
	sused = najdi_n_suseda(index, 2);
	if (sused > -1)
	{
		if (kapacity_n_vertikalne[sused] > 0)
			vysledok.push_back(sused);
	}
	sused = najdi_n_suseda(index, 3);
	if (sused > -1)
	{
		if (kapacity_n_horizontalne[sused] > 0)
			vysledok.push_back(sused);
	}



	return vysledok;

}


void graf::vypis_n()
{
	for (int i = 0; i < pv; i++)
	{
		std::cout << i << " vertikalne ma kapacitu: " << kapacity_n_vertikalne[i] << std::endl;
		std::cout << i << " horizontalne ma kapacitu: " << kapacity_n_horizontalne[i] << std::endl;
	
	}
}

void graf::vypis_s_a_t()
{

	for (int i = 0; i < pv; i++)
	{
		std::cout << i << " s ma kapacitu: " << kapacity_s[i];
		std::cout  << " t ma kapacitu: " << kapacity_t[i] << std::endl;

	}
}

void graf::cisti()
{
	kapacity_s.clear();
	kapacity_t.clear();
		kapacity_n_vertikalne.clear();
		kapacity_n_horizontalne.clear();
		 xx=0;
		 yy=0;
		 pv=0;


}

graf::graf()
{
}


graf::~graf()
{
}
