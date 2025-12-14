#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <numeric> // Nutné pro std::iota

// --- KONFIGURACE ---
const int POCET_VOLICU = 160000; 
const double SIGMA_KOEFICIENT_K = 0.5;

struct Kandidat {
    int id;
    std::string jmeno;
    std::string strana;
    std::string barva; 
    
    // Statistiky
    double celkove_skore = 0;
    double vazene_skore = 0;
    double prumer = 0;       
    double odchylka = 0;      
    double index_konsenzu = 0;
    bool zvolen = false;
    int kolo_zvoleni = 0;
};

struct Volic {
    std::vector<int> body;
    double vaha = 1.0;
};

int dej_body(int base, std::mt19937& rng) {
    std::uniform_int_distribution<> noise(-1, 1);
    int val = base + noise(rng);
    return std::max(0, std::min(5, val));
}

int main() {
    std::cout << "Spoustim volebni simulaci..." << std::endl;

    // 1. KANDIDÁTI
    std::vector<Kandidat> kandidati = {
        {0, "Andrej Babiš", "ANO", "#261163"},
        {1, "Petr Fiala", "ODS (SPOLU)", "#034ea2"},
        {2, "Vít Rakušan", "STAN", "#B5D333"},
        {3, "Ivan Bartoš", "Piráti", "#000000"},
        {4, "Tomio Okamura", "SPD", "#a82e2e"},
        {5, "Markéta P. Adamová", "TOP 09", "#7a1e76"},
        {6, "Marian Jurečka", "KDU-ČSL", "#ffd700"},
        {7, "Kateřina Konečná", "Stačilo!", "#ff0000"},
        {8, "Robert Šlachta", "Přísaha", "#1c3869"},
        {9, "Filip Turek", "Motoristé sobě", "#103753"},
        {10, "Jana Maláčová", "SOCDEM", "#eb5e28"}
    };

    // 2. GENERACE VOLIČŮ
    std::vector<Volic> volici;
    volici.reserve(POCET_VOLICU); // Optimalizace paměti
    std::mt19937 rng(42);
    
    std::discrete_distribution<> typ_volice({
        20, // 0: Vládní konzervativci
        15, // 1: Městští liberálové
        30, // 2: Jádro ANO
        10, // 3: Radikální nespokojení
        10, // 4: Protestní pravice
        15  // 5: Sjednocená levice
    }); 

    for(int i=0; i<POCET_VOLICU; ++i) {
        Volic v;
        v.body.resize(kandidati.size());
        int skupina = typ_volice(rng);
        
        switch(skupina) {
            case 0: // VLÁDNÍ KONZERVATIVCI
                v.body[0]= dej_body(0, rng); v.body[1]= dej_body(5, rng); v.body[2]= dej_body(3, rng);
                v.body[3]= dej_body(2, rng); v.body[4]= dej_body(0, rng); v.body[5]= dej_body(5, rng);
                v.body[6]= dej_body(4, rng); v.body[7]= dej_body(0, rng); v.body[8]= dej_body(1, rng);
                v.body[9]= dej_body(0, rng); v.body[10]= dej_body(1, rng);
                break;
            case 1: // LIBERÁLNÍ STŘED
                v.body[0]= dej_body(0, rng); v.body[1]= dej_body(2, rng); v.body[2]= dej_body(5, rng);
                v.body[3]= dej_body(5, rng); v.body[4]= dej_body(0, rng); v.body[5]= dej_body(3, rng);
                v.body[6]= dej_body(1, rng); v.body[7]= dej_body(0, rng); v.body[8]= dej_body(0, rng);
                v.body[9]= dej_body(0, rng); v.body[10]= dej_body(3, rng);
                break;
            case 2: // JÁDRO ANO
                v.body[0]= dej_body(5, rng); v.body[1]= dej_body(0, rng); v.body[2]= dej_body(0, rng);
                v.body[3]= dej_body(0, rng); v.body[4]= dej_body(3, rng); v.body[5]= dej_body(0, rng);
                v.body[6]= dej_body(1, rng); v.body[7]= dej_body(2, rng); v.body[8]= dej_body(4, rng);
                v.body[9]= dej_body(3, rng); v.body[10]= dej_body(2, rng);
                break;
            case 3: // PROTESTNÍ PRAVICE
                v.body[0]= dej_body(3, rng); v.body[1]= dej_body(1, rng); v.body[2]= dej_body(0, rng);
                v.body[3]= dej_body(0, rng); v.body[4]= dej_body(4, rng); v.body[5]= dej_body(0, rng);
                v.body[6]= dej_body(0, rng); v.body[7]= dej_body(1, rng); v.body[8]= dej_body(5, rng);
                v.body[9]= dej_body(5, rng); v.body[10]= dej_body(0, rng);
                break;
            case 4: // LEVICE
                v.body[0]= dej_body(3, rng); v.body[1]= dej_body(0, rng); v.body[2]= dej_body(0, rng);
                v.body[3]= dej_body(1, rng); v.body[4]= dej_body(3, rng); v.body[5]= dej_body(0, rng);
                v.body[6]= dej_body(1, rng); v.body[7]= dej_body(5, rng); v.body[8]= dej_body(2, rng);
                v.body[9]= dej_body(2, rng); v.body[10]= dej_body(5, rng);
                break;
        }
        
        volici.push_back(v);
    }

    // --- 1. MANDÁT (Popularita) ---
    for(const auto& v : volici) 
        for(int k=0; k<kandidati.size(); ++k) kandidati[k].celkove_skore += v.body[k];

    std::vector<int> idx(kandidati.size());
    std::iota(idx.begin(), idx.end(), 0);
    std::sort(idx.begin(), idx.end(), [&](int a, int b){return kandidati[a].celkove_skore > kandidati[b].celkove_skore;});
    
    int f1=idx[0], f2=idx[1];
    int h1=0, h2=0;
    for(const auto& v : volici) { if(v.body[f1]>v.body[f2]) h1++; else if(v.body[f2]>v.body[f1]) h2++; }
    int w1 = (h1>h2) ? f1 : f2;
    kandidati[w1].zvolen = true; kandidati[w1].kolo_zvoleni = 1;

    // --- 2. MANDÁT (Proporcionalita) ---
    for(auto& v : volici) v.vaha = 1.0 / (1.0 + v.body[w1]);
    
    for(const auto& v : volici) 
        for(int k=0; k<kandidati.size(); ++k) if(!kandidati[k].zvolen) kandidati[k].vazene_skore += (v.body[k] * v.vaha);

    std::vector<int> idx2;
    for(int k=0; k<kandidati.size(); ++k) if(!kandidati[k].zvolen) idx2.push_back(k);
    std::sort(idx2.begin(), idx2.end(), [&](int a, int b){return kandidati[a].vazene_skore > kandidati[b].vazene_skore;});
    
    f1=idx2[0]; f2=idx2[1]; h1=0; h2=0;
    for(const auto& v : volici) { if(v.body[f1]>v.body[f2]) h1++; else if(v.body[f2]>v.body[f1]) h2++; }
    int w2 = (h1>h2) ? f1 : f2;
    kandidati[w2].zvolen = true; kandidati[w2].kolo_zvoleni = 2;

    // --- 3. MANDÁT (Sigma Korekce) ---
    int w3 = -1;
    double max_ik = -9999.0;
    for(int k=0; k<kandidati.size(); ++k) {
        if(kandidati[k].zvolen) continue;
        double s=0, sq=0;
        for(const auto& v : volici) s+=v.body[k];
        double mu = s/POCET_VOLICU;
        for(const auto& v : volici) sq += std::pow(v.body[k]-mu, 2);
        double sigma = std::sqrt(sq/POCET_VOLICU);
        
        kandidati[k].prumer = mu;
        kandidati[k].odchylka = sigma;
        kandidati[k].index_konsenzu = mu - (SIGMA_KOEFICIENT_K * sigma);
        
        if(kandidati[k].index_konsenzu > max_ik) { max_ik = kandidati[k].index_konsenzu; w3 = k; }
    }
    kandidati[w3].zvolen = true; kandidati[w3].kolo_zvoleni = 3;

    // --- EXPORT ---
    std::ofstream out("data.js");
    out << "const vysledkyVoleb = {\n";
    out << "  pocetVolicu: " << POCET_VOLICU << ",\n";
    out << "  sigmaKoef: " << SIGMA_KOEFICIENT_K << ",\n";
    out << "  kandidati: [\n";
    for(int k=0; k<kandidati.size(); ++k) {
        out << "    {\n";
        out << "      id: " << k << ",\n";
        out << "      jmeno: \"" << kandidati[k].jmeno << "\",\n";
        out << "      strana: \"" << kandidati[k].strana << "\",\n";
        out << "      barva: \"" << kandidati[k].barva << "\",\n";
        out << "      skore1: " << kandidati[k].celkove_skore << ",\n";
        out << "      skore2: " << kandidati[k].vazene_skore << ",\n";
        out << "      prumer: " << kandidati[k].prumer << ",\n";
        out << "      sigma: " << kandidati[k].odchylka << ",\n";
        out << "      ik: " << kandidati[k].index_konsenzu << ",\n";
        out << "      zvolen: " << (kandidati[k].zvolen ? "true" : "false") << ",\n";
        out << "      mandat: " << kandidati[k].kolo_zvoleni << "\n";
        // Dynamická čárka pro JSON
        out << "    }" << (k == kandidati.size() - 1 ? "" : ",") << "\n";
    }
    out << "  ]\n";
    out << "};";
    out.close();

    std::cout << "Data uspesne vygenerovana do souboru 'data.js'." << std::endl;
    return 0;
}