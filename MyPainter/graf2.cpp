#include "graf2.h"

using namespace std;



QPoint graf2::daj_bod(int index)
{
	QPoint tmp;
	/*tmp.setX(index / yy);
	tmp.setY(index % yy);*/
	tmp.setX(index % xx);
	tmp.setY(index / xx);
	return tmp;
}

int graf2::pocet_vrcholov()
{
	return pv;
}

int graf2::rataj_index(int x, int y)
{
	//return (x * yy) + y; //toto je usporiadanie cislovania od hora dolu
	return (y * xx) + x; // cislovanie s lava do prava
}

void graf2::vytvor(int rozmer_x, int rozmer_y, int pocet)
{
	pv = pocet;
	xx = rozmer_x;
	yy = rozmer_y;

	index_s = pv + 1;
	index_t = -10;

	kapacity_s.resize(pocet);
	kapacity_t.resize(pocet);
	tok_s.resize(pocet);
	tok_t.resize(pocet);

	kapacity_n_horizontalne.resize(pocet);
	kapacity_n_vertikalne.resize(pocet);
	tok_n_horizontalne.resize(pocet);
	tok_n_vertikalne.resize(pocet);

	for (int i = 0; i < pocet; i++)
	{
		kapacity_s[i] = 0;
		kapacity_t[i] = 0;
		kapacity_n_horizontalne[i] = 0;
		kapacity_n_vertikalne[i] = 0;

		tok_s[i] = 0;
		tok_t[i] = 0;
		tok_n_horizontalne[i] = 0;
		tok_n_vertikalne[i] = 0;


	}
}

void graf2::nastav_kapacita_s(int index, int value)
{
	kapacity_s[index] = value;
}

void graf2::nastav_kapacita_t(int index, int value)
{
	kapacity_t[index] = value;
}

void graf2::nastav_kapacita_s(int x, int y, int value)
{
	int index = rataj_index(x, y);
	kapacity_s[index] = value;
}

void graf2::nastav_kapacita_t(int x, int y, int value)
{
	int index = rataj_index(x, y);
	kapacity_t[index] = value;
}

int graf2::daj_kapacita_s(int index)
{
	if (index < 0) return -1;
	return kapacity_s[index];
}

int graf2::daj_kapacita_t(int index)
{
	if (index < 0) return -1;
	return kapacity_t[index];
}

int graf2::daj_rezerva_t(int index)
{
	if (index < 0) return -1;
	return (kapacity_t[index] - tok_t[index]);
}

void graf2::nastav_kapacita_n_horizontalne(int index, int value)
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

void graf2::nastav_kapacita_n_vertikalne(int index, int value)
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

int graf2::najdi_n_suseda(int index, int smer)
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

}

void graf2::nastav_tok_s(int index, int tok)
{
	if (tok > kapacity_s[index]) cout << "velky tok !!!!" << endl;
	tok_s[index] = tok;
}

int graf2::daj_tok_s(int index)
{
	return tok_s[index];
}

void graf2::nastav_tok_t(int index, int tok)
{
	if (tok > kapacity_t[index]) cout << "velky tok !!!!" << endl;
	tok_t[index] = tok;
}

int graf2::daj_tok_t(int index)
{
	return tok_t[index];
}

int graf2::najdi_n_suseda_skapacitou(int index, int smer)
{
	if (index < 0) return -1;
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

int graf2::najdi_n_kapacita(int index, int smer)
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

void graf2::nastav_tok_n_susedov(int index, int sused, int value)
{
	if (daj_rezerva_n(index, sused) < 1)
	{
		cout << "PROBLEM";
		return;
	}
	if (najdi_n_suseda(index, 0) == sused)
	{
		tok_n_vertikalne[index] = value;
	}
	else if (najdi_n_suseda(index, 1) == sused)
	{
		tok_n_horizontalne[index] = value;
	}
	else if (najdi_n_suseda(index, 2) == sused)
	{
		tok_n_vertikalne[sused] = value;
	}
	else if (najdi_n_suseda(index, 3) == sused)
	{
		tok_n_horizontalne[sused] = value;
	}
	else
	{
		std::cout << "FAIL V HLADANI SUSEDOV S KAPACITAMI!!!!!!!!!!!!!!!" << endl;

	}


}

void graf2::pridaj_tok_n_susedov(int index, int sused, int value)
{
	/*if (daj_n_rezerva(index, sused) < 1)
	{
		cout << "PROBLEM";
		return;
	}*/
	if (najdi_n_suseda(index, 0) == sused)
	{
		tok_n_vertikalne[index] += value;
	}
	else if (najdi_n_suseda(index, 1) == sused)
	{
		tok_n_horizontalne[index] += value;
	}
	else if (najdi_n_suseda(index, 2) == sused)
	{
		tok_n_vertikalne[sused] += value;
	}
	else if (najdi_n_suseda(index, 3) == sused)
	{
		tok_n_horizontalne[sused] += value;
	}
	else
	{
		std::cout << "FAIL V HLADANI SUSEDOV S KAPACITAMI!!!!!!!!!!!!!!!" << endl;

	}


}

int graf2::daj_tok_n(int index, int smer)
{
	//int sused = najdi_n_suseda(index, smer);

	int sused = najdi_n_suseda_skapacitou(index, smer);
	if (sused > -1)
	{
		switch (smer)
		{
		case 0:
			return 	tok_n_vertikalne[index];
		case 1:
			return 	tok_n_horizontalne[index];
		case 2:
			return 	tok_n_vertikalne[sused];
		case 3:
			return 	tok_n_horizontalne[sused];
		default:
			break;
		}
	}
	return 0;
}

int graf2::daj_rezerva_n(int index, int sused){
	
	if (najdi_n_suseda(index, 0) == sused)
	{
		return(kapacity_n_vertikalne[index] - tok_n_vertikalne[index]);
	}
	else if (najdi_n_suseda(index, 1) == sused)
	{
		return  (kapacity_n_horizontalne[index] - tok_n_horizontalne[index]);
	}
	else if (najdi_n_suseda(index, 2) == sused)
	{
		return ( kapacity_n_vertikalne[sused] -	tok_n_vertikalne[sused]);
	}
	else if (najdi_n_suseda(index, 3) == sused)
	{
		return ( kapacity_n_horizontalne[sused] - tok_n_horizontalne[sused]);
	}
	else
	{
		std::cout << "FAIL V HLADANI REZERIEV!!!!!!!!!!!!!!!" << endl;

	}
}

int graf2::kapacita_n_susedov(int index, int sused)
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

	
}

void graf2::nastav_kapacita_n_susedov(int index, int sused, int value)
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


}

int graf2::najdi_n_suseda_srezervou(int index, int smer)
{
	if (index < 0) return -1;
	int sused = najdi_n_suseda(index, smer);
	if (sused > -1)
	{
		switch (smer)
		{
		case 0:
		{
			if ((kapacity_n_vertikalne[index] - tok_n_vertikalne[index]) > 0)
				return sused;
			else
				return -1;
		}
		case 1:
		{
			if ((kapacity_n_horizontalne[index] - tok_n_horizontalne[index]) > 0)
				return sused;
			else
				return -1;
		}
		case 2:
		{
			if ((kapacity_n_vertikalne[sused] - tok_n_vertikalne[sused]) > 0)
				return sused;
			else
				return -1;
		}
		case 3:
		{
			if ((kapacity_n_horizontalne[sused] - tok_n_horizontalne[sused]) > 0)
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


void graf2::nastav_n_vsmere(int index, int smer, int value)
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

QVector<int> graf2::najdi_susedov_skapacitou(int index)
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


void graf2::vypis_n()
{
	for (int i = 0; i < pv; i++)
	{
		std::cout << i << " vertikalne ma kapacitu: " << kapacity_n_vertikalne[i] << std::endl;
		std::cout << i << " horizontalne ma kapacitu: " << kapacity_n_horizontalne[i] << std::endl;

	}
}

void graf2::vypis_s_a_t()
{

	for (int i = 0; i < pv; i++)
	{
		std::cout << i << " s ma kapacitu: " << kapacity_s[i];
		std::cout << " t ma kapacitu: " << kapacity_t[i] << std::endl;

	}
}

void graf2::vypis_rezerva_n()
{
	for (int i = 0; i < pv; i++)
	{
		std::cout << i << " vertikalne ma rezervu: " << kapacity_n_vertikalne[i] - tok_n_vertikalne[i] << std::endl;
		std::cout << i << " horizontalne ma rezervu: " << kapacity_n_horizontalne[i] - tok_n_horizontalne[i] << std::endl;

	}
}

void graf2::vypis_rezerva_s_a_t()
{

	for (int i = 0; i < pv; i++)
	{
		std::cout << i << " s ma rezervu: " << kapacity_s[i] - tok_s[i];
		std::cout << " t ma rezervu: " << kapacity_t[i] - tok_t[i] << std::endl;

	}
}

void graf2::cisti()
{
	kapacity_s.clear();
	kapacity_t.clear();
	kapacity_n_vertikalne.clear();
	kapacity_n_horizontalne.clear();
	xx = 0;
	yy = 0;
	pv = 0;
	tok_s.clear();
	tok_t.clear();
	tok_n_vertikalne.clear();
	tok_n_horizontalne.clear();

}


int graf2::najdi_suseda_smer(int index, int smer)
{
	if (smer == -1)
	{
		return index_s;
	}
	if (smer == -2)
	{
		return index_t;
	}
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

}

int graf2::daj_tok_susedia_smer(int index, int smer)
{
	//int sused = najdi_n_suseda(index, smer);
	if (smer == -1)
	{
		return tok_s[index];
	}
	if (smer == -2)
	{
		return tok_t[index];
	}

	int sused = najdi_n_suseda_skapacitou(index, smer);
	if (sused > -1)
	{
		switch (smer)
		{
		case 0:
			return 	tok_n_vertikalne[index];
		case 1:
			return 	tok_n_horizontalne[index];
		case 2:
			return 	tok_n_vertikalne[sused];
		case 3:
			return 	tok_n_horizontalne[sused];			
		default:
			break;
		}
	}
	return 0;
}
/*
void graf2::nastav_tok_susedia_smer(int index, int sused, int value)
{
	if (smer == -1)
	{
		tok_s[index] = value;
	}
	if (smer == -2)
	{
		tok_t[index] = value;
	}
	if (daj_rezerva_n(index, sused) < 1)
	{
		cout << "PROBLEM";
		return;
	}
	if (najdi_n_suseda(index, 0) == sused)
	{
		tok_n_vertikalne[index] = value;
	}
	else if (najdi_n_suseda(index, 1) == sused)
	{
		tok_n_horizontalne[index] = value;
	}
	else if (najdi_n_suseda(index, 2) == sused)
	{
		tok_n_vertikalne[sused] = value;
	}
	else if (najdi_n_suseda(index, 3) == sused)
	{
		tok_n_horizontalne[sused] = value;
	}
	else
	{
		std::cout << "FAIL V HLADANI SUSEDOV S KAPACITAMI!!!!!!!!!!!!!!!" << endl;

	}


}
*/
int graf2::najdi_suseda_rezerva_smer(int index, int smer)
{
	if (smer == -1)
	{
		if (kapacity_s[index] - tok_s[index] > 0)
			return index_s;
		else
			return -1;
	}
	if (smer == -2)
	{
		if (kapacity_t[index] - tok_t[index] > 0)
			return index_t;
		else
			return -1;
	}
	if (index < 0) return -1;
	int sused = najdi_suseda_smer(index, smer);
	if (sused > -1 )
	{
		switch (smer)
		{
		case 0:
		{
			if ((kapacity_n_vertikalne[index] - tok_n_vertikalne[index]) > 0)
				return sused;
			else
				return -1;
		}
		case 1:
		{
			if ((kapacity_n_horizontalne[index] - tok_n_horizontalne[index]) > 0)
				return sused;
			else
				return -1;
		}
		case 2:
		{
			if ((kapacity_n_vertikalne[sused] - tok_n_vertikalne[sused]) > 0)
				return sused;
			else
				return -1;
		}
		case 3:
		{
			if ((kapacity_n_horizontalne[sused] - tok_n_horizontalne[sused]) > 0)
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


graf2::graf2()
{
}


graf2::~graf2()
{
}
