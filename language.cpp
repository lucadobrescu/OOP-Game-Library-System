#include <iostream>
#include <string>
#include <vector>
#include <iomanip> 

using namespace std;
class JocVideo {
protected:
    string nume;
    int zi, luna, an;
    int nr_note;
    vector<int> note;

public:
    JocVideo(string nume, int zi, int luna, int an, int nr_note, vector<int> note)
        : nume(nume), zi(zi), luna(luna), an(an), nr_note(nr_note), note(note) {}

    virtual ~JocVideo() {}
    int getZi() { return zi; }
    int getLuna() { return luna; }
    int getAn() { return an; }
    std::string getNume() { return nume; }

    virtual void display() = 0;
    virtual void get_playtime(int a, float b) = 0;

    float calculeazaMedie() {
        if (nr_note == 0) return 0.0f;
        float suma = 0;
        for (int n : note) {
            suma += n;
        }
        return suma / nr_note;
    }

    string getNume() { return nume; }

    bool esteLansatDupa(int z, int l, int a) {
        if (an != a) return an > a;
        if (luna != l) return luna > l;
        return zi > z;
    }
    
    bool esteMaiVechi(JocVideo* altJoc) {
        if (an != altJoc->an) return an < altJoc->an;
        if (luna != altJoc->luna) return luna < altJoc->luna;
        return zi < altJoc->zi;
    }
};

class JocSinglePlayer : public JocVideo {
private:
    int nr_nivele;

public:
    JocSinglePlayer(string n, int z, int l, int a, int nr, vector<int> nt, int nivele)
        : JocVideo(n, z, l, a, nr, nt), nr_nivele(nivele) {}

    void display() override {
        cout << "singleplayer: " << nume << " - " << zi << "/" << luna << "/" << an << " - " << nr_nivele << endl;
    }

    void get_playtime(int a, float b) override {
        float timp = nr_nivele * a * b;
        cout << nume << ": " << timp << endl;
    }
};

class JocMultiPlayer : public JocVideo {
private:
    int nr_meciuri;

public:
    JocMultiPlayer(string n, int z, int l, int a, int nr, vector<int> nt, int meciuri)
        : JocVideo(n, z, l, a, nr, nt), nr_meciuri(meciuri) {}

    void display() override {
        cout << "multiplayer: " << nume << " - " << zi << "/" << luna << "/" << an << " - " << nr_meciuri << endl;
    }

    void get_playtime(int a, float b) override {
        float timp = ((float)nr_meciuri / a) * b;
        cout << nume << ": " << timp << endl;
    }
};

class JocVideoHandler {
private:
    vector<JocVideo*> lista_jocuri;

public:
    ~JocVideoHandler() {
        for (JocVideo* joc : lista_jocuri) {
            delete joc;
        }
    }

    void citireDate() {
        int nr_jocuri;
        cin >> nr_jocuri;

        for (int i = 0; i < nr_jocuri; i++) {
            string nume;
            int zi, luna, an, nr_note;
            vector<int> note;
            string tip;

            cin.ignore(); 
            getline(cin, nume); 

            cin >> zi >> luna >> an;
            cin >> nr_note;

            for (int j = 0; j < nr_note; j++) {
                int nota;
                cin >> nota;
                note.push_back(nota);
            }

            cin >> tip;

            if (tip == "singleplayer") {
                int nivele;
                cin >> nivele;
                lista_jocuri.push_back(new JocSinglePlayer(nume, zi, luna, an, nr_note, note, nivele));
            } else if (tip == "multiplayer") {
                int meciuri;
                cin >> meciuri;
                lista_jocuri.push_back(new JocMultiPlayer(nume, zi, luna, an, nr_note, note, meciuri));
            }
        }
    }

    void executaComanda(int comanda) {
        if (lista_jocuri.empty()) return;

        switch (comanda) {
            case 1: { 
                for (JocVideo* joc : lista_jocuri) {
                    joc->display();
                }
                break;
            }
            case 2: {
                JocVideo* maxJoc = lista_jocuri[0];
                float maxMedie = maxJoc->calculeazaMedie();

                for (JocVideo* joc : lista_jocuri) {
                    if (joc->calculeazaMedie() > maxMedie) {
                        maxMedie = joc->calculeazaMedie();
                        maxJoc = joc;
                    }
                }
                
                cout << maxJoc->getNume() << ": " << fixed << setprecision(2) << maxMedie << endl;
                break;
            }
            case 3: {
                int z, l, a;
                cin >> z >> l >> a;
                for (JocVideo* joc : lista_jocuri) {
                    if (joc->esteLansatDupa(z, l, a)) {
                        cout << joc->getNume() << ": " << joc->getZi() << "/" << joc->getLuna() << "/" << joc->getAn() << endl;
                    }
                }
                break;
            }
            case 4: { 
                JocVideo* celMaiVechi = lista_jocuri[0];
                JocVideo* celMaiNou = lista_jocuri[0];

                for (JocVideo* joc : lista_jocuri) {
                    if (joc->esteMaiVechi(celMaiVechi)) celMaiVechi = joc;
                    if (celMaiNou->esteMaiVechi(joc)) celMaiNou = joc;
                }
                celMaiNou->display();
                celMaiVechi->display();
                break;
            }
            case 5: {
                int jucatori;
                float timp_mediu;
                cin >> jucatori >> timp_mediu;
                
                for (JocVideo* joc : lista_jocuri) {
                    joc->get_playtime(jucatori, timp_mediu);
                }
                break;
            }
        }
    }
};
int main() {
    JocVideoHandler handler;
    
    handler.citireDate();
    
    int comanda;
    cin >> comanda;
    
    handler.executaComanda(comanda);

    return 0;
}