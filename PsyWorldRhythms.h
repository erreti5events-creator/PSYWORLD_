#pragma once
// Database dei ritmi del mondo (trascrizioni semplificate per un solo suono).
// Simboli:  .  pausa   g  ghost   x  colpo   X  accento   l  tono basso   h  tono alto (slap)
// beats = durata del ciclo in quarti (4 = una battuta 4/4; 3.5 = 7/8; 4.5 = 9/8 ...)
// swing = swing tipico dello stile (0 = dritto, 0.5 = molto shuffle)
#include <vector>

namespace pw
{
struct Rhythm
{
    const char* name;
    const char* steps;
    float beats;
    float swing;
    const char* desc;
};

struct Country
{
    const char* name;
    float lat, lon;
    std::vector<Rhythm> rhythms;
};

inline const std::vector<Country>& getCountries()
{
    static const std::vector<Country> c =
    {
        { "Cuba", 21.5f, -79.0f, {
            { "Son Clave 3-2",   "X..x..x...x.x...", 4, 0.0f, "La chiave ritmica della salsa e del son: tre colpi, poi due." },
            { "Rumba Clave",     "X..x...x..x.x...", 4, 0.0f, "Come la son clave ma col terzo colpo ritardato: piu' tesa e africana." },
            { "Tumbao Conga",    "g.g.h.g.g.g.llh.", 4, 0.05f, "Il giro di conga della salsa: ghost di palmo e toni aperti sul 4." },
            { "Bembe 12/8",      "X.x.xx.x.x.x",     4, 0.0f, "La campana standard afro-cubana a 7 colpi su 12 pulsazioni." } } },

        { "Brazil", -10.0f, -52.0f, {
            { "Samba Tamborim",  "x.xx.xx.x.xx.xx.", 4, 0.12f, "Il tamborim della batucada: fitto, sincopato, con la tipica spinta della samba." },
            { "Bossa Nova",      "x..x..x...x..x..", 4, 0.05f, "La clave della bossa nova, morbida e sospesa." },
            { "Baiao",           "X..x..x.X..x..x.", 4, 0.0f, "Ritmo del nord-est (zabumba): figura 3+3+2 ripetuta." },
            { "Maracatu",        "X.x.x.X.x.xxX.x.", 4, 0.0f, "Tamburi alfaia di Recife: pesante e marziale." } } },

        { "Argentina", -34.0f, -64.0f, {
            { "Tango 3-3-2",     "X..x..x.X..x..x.", 4, 0.0f, "Il marcato sincopato della milonga e del tango." },
            { "Chacarera 6/8",   "X.xx.xX.x.xX",     4, 0.0f, "Danza folk in 6/8 con l'ambiguita' 6/8 - 3/4." } } },

        { "Colombia", 4.5f, -74.0f, {
            { "Cumbia",          "l.hhl.hhl.hhl.hh", 4, 0.05f, "Il passo strisciato della cumbia, con il tamburo alegre." },
            { "Champeta",        "X..x..x.x.x.X..x", 4, 0.0f, "Afro-colombiana di Cartagena, influenzata dal soukous." } } },

        { "Peru", -9.0f, -75.0f, {
            { "Festejo",         "X.xX.x.xX.x.",     4, 0.0f, "Afro-peruviano suonato sul cajon, in 12/8." } } },

        { "Mexico", 23.0f, -102.0f, {
            { "Son Jarocho",     "X.x.X.x.x.X.",     4, 0.0f, "Sesquialtera 6/8 - 3/4 di Veracruz." },
            { "Huapango",        "x.xx.x.xx.x.",     4, 0.0f, "Ritmo huasteco saltellante con accenti spostati." } } },

        { "Dominican Rep.", 19.0f, -70.5f, {
            { "Merengue",        "X.x.xxx.X.x.xxx.", 4, 0.0f, "La tambora del merengue: veloce e martellante." },
            { "Bachata",         "x.xxx.x.x.xxx.x.", 4, 0.0f, "Bongo della bachata, con il colpo di chiusura sul 4." } } },

        { "Puerto Rico", 18.2f, -66.5f, {
            { "Dembow",          "X..xX.x.X..xX.x.", 4, 0.0f, "La base del reggaeton (nata dal dancehall)." },
            { "Bomba Sica",      "x.xx.x.xx.xx.x.x", 4, 0.0f, "Bomba tradizionale, dialogo tra tamburo e danzatore." } } },

        { "Jamaica", 18.1f, -77.3f, {
            { "One Drop",        "g.g.g.g.X.g.g.g.", 4, 0.15f, "Il reggae roots: tutto il peso sul terzo tempo." },
            { "Steppers",        "X.g.X.g.X.g.X.g.", 4, 0.1f, "Cassa su ogni tempo: dub e roots militante." },
            { "Dancehall",       "X..x..x.X..x..x.", 4, 0.0f, "La figura 3-3-2 del dancehall digitale." } } },

        { "Trinidad", 10.5f, -61.3f, {
            { "Soca",            "X..xX.x.X..xX.x.", 4, 0.0f, "Il motore del carnevale caraibico." } } },

        { "USA", 39.0f, -98.0f, {
            { "Funk",            "X.g.x.gXg.Xgx.g.", 4, 0.08f, "Groove funk anni '70 con ghost notes." },
            { "Boom Bap",        "X......x.xX...x.", 4, 0.18f, "Hip-hop anni '90, pesante e swingato." },
            { "Second Line",     "X..x..x...x.x.x.", 4, 0.2f, "Le parate di New Orleans." },
            { "Footwork",        "X..x..x.X..x..x.", 2, 0.0f, "Chicago, 160 BPM: terzine spezzate a doppia velocita'." } } },

        { "UK", 53.0f, -2.0f, {
            { "Jungle",          "X.x...x.gXx.g.x.", 2, 0.0f, "Breakbeat tagliato a doppia velocita', stile amen." },
            { "2-Step Garage",   "X......x..X.....", 4, 0.2f, "UK garage: cassa spezzata e molto swing." },
            { "Breakcore",       "XxgXx.Xxg.XXxgXx", 2, 0.0f, "Caos controllato: colpi fitti e accenti casuali." },
            { "IDM",             "X.gxg..xXgg.x.gx", 4, 0.07f, "Ritmo intelligente e storto, alla Warp Records." } } },

        { "Ireland", 53.4f, -8.0f, {
            { "Jig 6/8",         "X.xx.xX.xx.x",     4, 0.0f, "Il bodhran della jig, in 6/8." },
            { "Reel",            "X.xxx.xxX.xxx.xx", 4, 0.05f, "Reel veloce in 4/4." } } },

        { "Spain", 40.0f, -4.0f, {
            { "Buleria",         "X..X..X.X.X.",     4, 0.0f, "Compas flamenco di 12 con accenti su 12, 3, 6, 8, 10." },
            { "Solea",           "X..X..X.X.X.",     8, 0.0f, "Lo stesso compas della buleria, lento e solenne." },
            { "Tangos",          "l.hhl.hh",         4, 0.0f, "Flamenco in 4: palmas e cajon." } } },

        { "Italy", 42.8f, 12.5f, {
            { "Tarantella",      "X..x..X.xx.x",     4, 0.0f, "La danza del sud in 6/8, col tamburello." },
            { "Pizzica",         "X.xx.xX.xX.x",     4, 0.0f, "Pizzica salentina: il tamburello che non si ferma mai." } } },

        { "Greece", 39.0f, 22.0f, {
            { "Kalamatianos 7/8", "X..x.x.",         3.5f, 0.0f, "Danza in 7/8 (3+2+2)." },
            { "Tsifteteli",      "l..hl.h.",         4, 0.0f, "Ritmo da danza del ventre greco-turco." } } },

        { "Bulgaria", 42.7f, 25.5f, {
            { "Ruchenitsa 7/8",  "X.x.x..",          3.5f, 0.0f, "Ritmo zoppo 2+2+3." },
            { "Kopanitsa 11/8",  "X.x.x..x.x.",      5.5f, 0.0f, "Undici ottavi: 2+2+3+2+2." },
            { "Daichovo 9/8",    "X.x.x.x..",        4.5f, 0.0f, "Nove ottavi: 2+2+2+3." } } },

        { "Turkey", 39.0f, 35.0f, {
            { "Karsilama 9/8",   "l.h.l.h..",        4.5f, 0.0f, "Aksak in 9/8 (2+2+2+3) della tradizione turca." },
            { "Curcuna 10/8",    "l..h.l.h..",       5, 0.0f, "Dieci ottavi 3+2+2+3." } } },

        { "Morocco", 31.0f, -7.0f, {
            { "Gnawa",           "xx.xx.xx.xx.",     4, 0.0f, "Le qraqeb (nacchere di ferro) della trance gnawa." },
            { "Chaabi 6/8",      "X..x.xX..x.x",     4, 0.0f, "Ritmo popolare da festa in 6/8." } } },

        { "Egypt", 26.0f, 30.0f, {
            { "Maqsum",          "lh.hl.h.",         4, 0.0f, "Dum-tek-tek-dum-tek: il ritmo base della musica araba." },
            { "Baladi",          "ll.hl.h.",         4, 0.0f, "Come il maqsum ma con due dum all'inizio: piu' terroso." },
            { "Saidi",           "lh.ll.h.",         4, 0.0f, "Dall'alto Egitto, con il doppio dum in mezzo." },
            { "Malfuf",          "l..h..h.",         2, 0.0f, "Veloce e circolare, per entrate e assoli." } } },

        { "Ethiopia", 9.0f, 39.0f, {
            { "Eskista 6/8",     "xx.x.xxx.x.x",     4, 0.0f, "Il 6/8 delle danze delle spalle." } } },

        { "Senegal", 14.5f, -14.5f, {
            { "Mbalax",          "X.xxg.x.X.xg.xx.", 4, 0.0f, "Il sabar wolof che ha fatto ballare Dakar." },
            { "Sabar",           "xhx.l.hhx.l.h.x.", 4, 0.0f, "Frasi di tamburo sabar con toni alti e bassi." } } },

        { "Guinea", 10.0f, -10.0f, {
            { "Kuku",            "x.hh.lhx.hh.lh.", 4, 0.0f, "Ritmo djembe della foresta, festoso." },
            { "Dununba 12/8",    "l..h.hl..h.h",     4, 0.0f, "La danza degli uomini forti, sui dunun." } } },

        { "Ghana", 8.0f, -1.2f, {
            { "Agbekor",         "X.x.xx.x.x.x",     4, 0.0f, "La campana ewe a 7 colpi, madre di tanti ritmi afro-caraibici." },
            { "Kpanlogo",        "x..x..x...x.x...", 4, 0.0f, "Ritmo ga di Accra, cugino della clave." },
            { "Gahu",            "x..x..x...x...x.", 4, 0.0f, "Campana del gahu: una clave allungata." } } },

        { "Nigeria", 9.0f, 8.0f, {
            { "Afrobeat",        "X.gx..x.xg.x.gx.", 4, 0.05f, "Il groove di Lagos anni '70, fitto e ipnotico." },
            { "Highlife",        "X.x.x.xx.x.xx.x.", 4, 0.0f, "Chitarre e campana dell'highlife." } } },

        { "Congo DR", -3.0f, 23.0f, {
            { "Soukous",         "X.xX.xX.X.xX.xX.", 4, 0.0f, "Il seben veloce della rumba congolese." } } },

        { "South Africa", -29.0f, 24.0f, {
            { "Amapiano",        "X.....x...x.x...", 4, 0.1f, "Il log drum sincopato del piano di Pretoria." },
            { "Gqom",            "X..x..x..x..x...", 4, 0.0f, "Durban: figure 3-3-3-3-4, scure e spezzate." },
            { "Kwaito",          "X...X.x.X...X.x.", 4, 0.05f, "House rallentata di Soweto." } } },

        { "Iran", 32.0f, 53.0f, {
            { "Persian 6/8",     "X..xx.X.xx.x",     4, 0.0f, "Il 6/8 del tombak per le danze." } } },

        { "India", 22.0f, 79.0f, {
            { "Teental",         "XllXXllXXhhhhllX", 8, 0.0f, "Ciclo di 16 matra (dha dhin dhin dha...) sulla tabla." },
            { "Keherwa",         "XgxhxlXh",         4, 0.0f, "Ciclo di 8, il piu' usato nella musica leggera." },
            { "Rupak",           "hhhlhlh",          3.5f, 0.0f, "Ciclo di 7 che parte dal vuoto (khali)." },
            { "Jhaptaal",        "XhXXhhhXXh",       5, 0.0f, "Ciclo di 10 (2+3+2+3)." } } },

        { "Indonesia", -7.5f, 110.0f, {
            { "Kotekan",         "x.xx.x.xx.xx.x.x", 4, 0.0f, "Figure a incastro del gamelan balinese." },
            { "Kendang",         "l.h.lhh.l.hhl.h.", 4, 0.0f, "Il tamburo che guida il gamelan giavanese." } } },

        { "Japan", 36.0f, 138.0f, {
            { "Matsuri Taiko",   "X.xxX.xxX.x.X.x.", 4, 0.0f, "Taiko da festival, potente e regolare." },
            { "Don Doko",        "X.xX.xX.xX.xX.xx", 4, 0.0f, "Il 'don-doko' dei tamburi giapponesi." } } },

        { "Korea", 36.0f, 128.0f, {
            { "Semachi",         "l..h.hl..",        4.5f, 0.0f, "Ciclo di 9 del janggu, ondeggiante." },
            { "Jajinmori",       "X..x..x.xx..",     4, 0.0f, "12/8 veloce del pansori e del samulnori." } } },
    };
    return c;
}
} // namespace pw
