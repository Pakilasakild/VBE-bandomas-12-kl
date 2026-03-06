#include <bits/stdc++.h>

using namespace std;

ifstream in ("duomenys.txt");
ofstream out ("rezultatai.txt");

struct Mokinys
{
    string vardPav;
    string kodas;
    string klase;
    vector<string> dalykai;
    int kiekEgz = -1;
    bool teisingiPasirinktiEgz = true;
    bool yraBL = false;
    bool yraMat = false;
};

struct Klases
{
    string klase;
    int kiekis;
};

struct Dalykai
{
    string dalykas;
    int kiekis;
};

int apskaiciuojamIDSuma (string ID)
{
    int id = stoi(ID.substr(6, 4));
    int skaicius = id / 1000 + id / 100 % 10 + id / 10 % 10 + id % 10;
    return skaicius;
}

bool teisingasID (string ID)
{
    return apskaiciuojamIDSuma(ID) == 15;
}

void rikiavimas(vector<pair<string, int>>& dalykai)
{
    for (int i = 0; i < dalykai.size() - 1; i++)
    {
        for (int j = 0; j < dalykai.size() - 1 - i; j++)
        {
            if (dalykai[j].second < dalykai[j + 1].second ||
               (dalykai[j].second == dalykai[j + 1].second &&
                dalykai[j].first > dalykai[j + 1].first))
            {
                pair<string, int> temp = dalykai[j];
                dalykai[j] = dalykai[j + 1];
                dalykai[j + 1] = temp;
            }
        }
    }
}

int main()
{

    ///PIRMA DALIS

    int n;
    in >> n;
    Mokinys mokiniai[n];
    Klases klases[3];
    klases[0].klase = "12a";
    klases[0].kiekis = 0;
    klases[1].klase = "12b";
    klases[1].kiekis = 0;
    klases[2].klase = "12c";
    klases[2].kiekis = 0;
    for (int i = 0; i < n; i++)
    {
        string mokinioDuomenysv, mokinioDuomenys;
        in >> mokinioDuomenysv >> mokinioDuomenys;
        int poz = 0;
        for (int j = 0; j < mokinioDuomenys.length(); j++)
        {
            if (mokinioDuomenys[j] == ';')
            {
                mokiniai[i].vardPav = mokinioDuomenysv + " " + mokinioDuomenys.substr(0, j);
                poz = j+1;
                mokiniai[i].kodas = mokinioDuomenys.substr(poz, 10);
                mokiniai[i].klase = mokinioDuomenys.substr(mokinioDuomenys.length() - 3, 3);
                break;
            }
        }
    }
    for (int i = 0; i < n; i++)
    {
        if (mokiniai[i].klase == "12a")
        {
            klases[0].kiekis++;
        }
        else if (mokiniai[i].klase == "12b")
        {
            klases[1].kiekis++;
        }
        else if (mokiniai[i].klase == "12c")
        {
            klases[2].kiekis += 1;
        }
    }
    for (int i = 0; i < 3; i++)
    {
        if (i != 2)
        {
            out << klases[i].kiekis << " ";
        }
        else
        {
            out << klases[i].kiekis;
        }
    }
    out << '\n';
    int netID = 0;
    for (int i = 0; i < n; i++)
    {
        bool ID = teisingasID(mokiniai[i].kodas);
        netID += ID;
    }
    out << n - netID << "\n";
    for (int i = 0; i < n; i++)
    {
        if (teisingasID(mokiniai[i].kodas) == 0)
        {
            out << mokiniai[i].vardPav << " " << mokiniai[i].kodas << " " << apskaiciuojamIDSuma(mokiniai[i].kodas) << '\n';
        }
    }


    ///ANTRA DALIS

    unordered_map<string, int> yraDalyku;

    for (int i = 0; i < n; i++)
    {
        string mok;
        in >> mok;
        int poz = 11;
        for (int j = 11; j < mok.length(); j++)
        {
            if (mok[j] == ';')
            {
                for (int k = 0; k < n; k++)
                {
                    if (mok.substr(0, 10) == mokiniai[k].kodas)
                    {
                        mokiniai[k].dalykai.push_back(mok.substr(poz, j - poz));
                        string dalykas = mok.substr(poz, j - poz);
                        if (yraDalyku.find(dalykas) == yraDalyku.end())
                        {
                            yraDalyku.insert({dalykas, 1});
                        }
                        else
                        {
                            yraDalyku[dalykas] += 1;
                        }
                        poz = j + 1;
                    }
                }
            }
            if (j == mok.length() - 1)
            {
                for (int k = 0; k < n; k++)
                {
                    if (mok.substr(0, 10) == mokiniai[k].kodas)
                    {
                        mokiniai[k].dalykai.push_back(mok.substr(poz, j + 1 - poz));
                        string dalykas = mok.substr(poz, j + 1 - poz);
                        if (yraDalyku.find(dalykas) == yraDalyku.end())
                        {
                            yraDalyku.insert({dalykas, 1});
                        }
                        else
                        {
                            yraDalyku[dalykas] += 1;
                        }
                        poz = j + 1;
                    }
                }

            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        mokiniai[i].kiekEgz = mokiniai[i].dalykai.size();
        if (mokiniai[i].kiekEgz > 7 || mokiniai[i].kiekEgz < 3)
        {
            mokiniai[i].teisingiPasirinktiEgz = false;
        }
        for (int j = 0; j < mokiniai[i].dalykai.size(); j++)
        {
            if (mokiniai[i].dalykai[j] == "BL")
            {
                mokiniai[i].yraBL = true;
            }
            if (mokiniai[i].dalykai[j] == "MAT")
            {
                mokiniai[i].yraMat = true;
            }
        }
    }
    for (int i = 0; i < n; i++)
    {
        if ((!mokiniai[i].teisingiPasirinktiEgz && mokiniai[i].kiekEgz > 0))
        {
            out << mokiniai[i].vardPav << '\n';
        }
        else if ((!mokiniai[i].yraBL || !mokiniai[i].yraMat) && (mokiniai[i].kiekEgz > 0))
        {
            out << mokiniai[i].vardPav << '\n';
        }
    }

    vector<pair<string, int>> dalykai(yraDalyku.begin(), yraDalyku.end());
    rikiavimas(dalykai);
    for (auto dalykas : dalykai)
{
    out << dalykas.first << " " << dalykas.second << '\n';
}
    return 0;
}
