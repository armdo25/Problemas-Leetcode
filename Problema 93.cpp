#include <string>
#include <vector>
using namespace std;

class Solution {
private:
    struct Nodo {
        string segmento;
        vector<Nodo> hijos;

        Nodo(string valor) : segmento(valor) {}
    };

    // crear hijo por cada segmento válido que puede seguir
    void construir(Nodo& nodo, const string& s, int inicio, int nivel) {
        int restantes = static_cast<int>(s.size()) - inicio;
        int faltan = 4 - nivel;

        if (nivel == 4 || restantes < faltan || restantes > 3 * faltan) {
            return;
        }

        int valor = 0;

        for (int largo = 1; largo <= 3 && largo <= restantes; largo++) {
            if (largo > 1 && s[inicio] == '0') {
                break;
            }

            valor = valor * 10 + (s[inicio + largo - 1] - '0');
            if (valor > 255) {
                break;
            }

            nodo.hijos.emplace_back(s.substr(inicio, largo));
            construir(nodo.hijos.back(), s, inicio + largo, nivel + 1);
        }
    }

    // recorrer el árbol y guardar las rutas que forman completamente la IP 
    void recorrer(const Nodo& nodo, string ip, int nivel,
                  int usados, int total, vector<string>& resultado) {
        if (nivel == 4) {
            if (usados == total) {
                resultado.push_back(ip);
            }
            return;
        }

        for (const Nodo& hijo : nodo.hijos) {
            string nuevaIp = ip;
            if (nivel > 0) {
                nuevaIp += ".";
            }
            nuevaIp += hijo.segmento;

            int largo = hijo.segmento.size();
            recorrer(hijo, nuevaIp, nivel + 1, usados + largo,
                     total, resultado);
        }
    }

public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> resultado;
        Nodo raiz("");

        construir(raiz, s, 0, 0);
        recorrer(raiz, "", 0, 0, s.size(), resultado);

        return resultado;
    }
};
