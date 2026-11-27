#pragma once
#include<vector>
#include<QPoint>
#include<iostream>
#include<QVector>


class graf2
{
private:
	int xx;
	int yy;
	int pv;
	int index_s;
	int index_t;
	std::vector<int> kapacity_s;
	std::vector<int> kapacity_t;
	std::vector<int> tok_s;
	std::vector<int> tok_t;
	//vector<int> kapacity_n;

	std::vector<int> kapacity_n_vertikalne;
	std::vector<int> kapacity_n_horizontalne;
	std::vector<int> tok_n_vertikalne;
	std::vector<int> tok_n_horizontalne;




public:
	QPoint daj_bod(int index);

	int pocet_vrcholov();
	int rataj_index(int x, int y);

	void vytvor(int rozmer_x, int rozmer_y, int pocet);
	void nastav_kapacita_s(int index, int value);
	
	
	void nastav_kapacita_t(int index, int value);

	void nastav_kapacita_s(int x, int y, int value);

	void nastav_kapacita_t(int x, int y, int value);

	int daj_kapacita_s(int index);

	int daj_kapacita_t(int index);

	int daj_rezerva_t(int index);

	void nastav_kapacita_n_horizontalne(int index, int value);

	void nastav_kapacita_n_vertikalne(int index, int value);

	int najdi_n_suseda(int index, int smer);
	void nastav_tok_s(int index, int tok);
	
	int daj_tok_s(int index);
	void nastav_tok_t(int index, int tok);
	
	int daj_tok_t(int index);
	int najdi_n_suseda_skapacitou(int index, int smer);
	int najdi_n_kapacita(int index, int smer);
	void nastav_tok_n_susedov(int index, int sused, int value);
	void pridaj_tok_n_susedov(int index, int sused, int value);
	int daj_tok_n(int index, int smer);
	
	
	int daj_rezerva_n(int index, int sused);
	int kapacita_n_susedov(int index, int sused);

	void nastav_kapacita_n_susedov(int index, int sused, int value);

	int najdi_n_suseda_srezervou(int index, int smer);

	void nastav_n_vsmere(int index, int smer, int value);

	QVector<int> najdi_susedov_skapacitou(int index);

	void vypis_n();



	void vypis_s_a_t();

	void vypis_rezerva_n();

	void vypis_rezerva_s_a_t();

	void cisti();

	int najdi_suseda_smer(int index, int smer);

	int daj_tok_susedia_smer(int index, int smer);

	void nastav_tok_susedia_smer(int index, int sused, int value);

	int najdi_suseda_rezerva_smer(int index, int smer);

	graf2();
	~graf2();
};

