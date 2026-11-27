#pragma once
#include<vector>
#include<QPoint>
#include<iostream>
#include<QVector>


class graf
{
private:
	int xx;
	int yy;
	int pv;
	std::vector<int> kapacity_s;
	std::vector<int> kapacity_t;
	//vector<int> kapacity_n;

	std::vector<int> kapacity_n_vertikalne;
	std::vector<int> kapacity_n_horizontalne;


	


public:
	QPoint daj_bod(int index);

	int pocet_vrcholov();
	int rataj_index(int x, int y);

	void vytvor(int rozmer_x, int rozmer_y, int pocet);
	void nastav_s(int index, int value);
	void nastav_t(int index, int value);
	void nastav_s(int x, int y, int value);
	void nastav_t(int x, int y, int value);

	int hodnota_s(int index);
	int hodnota_t(int index);

	void nastav_n_horizontalne(int index, int value);
	void nastav_n_vertikalne(int index, int value);

	int najdi_n_suseda(int index, int smer);
	int najdi_n_suseda_skapacitou(int index, int smer);
	int najdi_n_kapacita(int index, int smer);
	int kapacita_n_susedov(int index, int sused);

	void nastav_kapacita_n_susedov(int index, int sused, int value);

	void nastav_n_vsmere(int index, int smer, int value);

	QVector<int> najdi_susedov_skapacitou(int index);

	void vypis_n();

	

	void vypis_s_a_t();

	void cisti();

	graf();
	~graf();
};

