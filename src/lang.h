#pragma once
#include <string>
#include <array>

enum Language {
    LANG_TR = 0,
    LANG_EN,
    LANG_ES,
    LANG_DE,
    LANG_FR,
    LANG_PT,
    LANG_IT,
    LANG_COUNT
};

struct LangStrings {
    const wchar_t* langName;
    const wchar_t* title;
    const wchar_t* launchButton;
    const wchar_t* activeGames;
    const wchar_t* clearingLocks;
    const wchar_t* launched;
    const wchar_t* notFound;
    const wchar_t* runAsAdmin;
    const wchar_t* freeNotice;
    const wchar_t* howToUse;
    const wchar_t* step1;
    const wchar_t* step2;
    const wchar_t* step3;
    const wchar_t* step4;
    const wchar_t* step5;
    const wchar_t* goodGames;
    const wchar_t* contactUs;
    const wchar_t* saved;
};

inline constexpr std::array<LangStrings, LANG_COUNT> g_Lang = {{
    // Turkish
    {
        L"T\u00fcrk\u00e7e",
        L"ROBLOX MULTI",
        L"YEN\u0130 OYUN A\u00c7",
        L"Aktif Oyunlar",
        L"Kilitler temizleniyor...",
        L"Ba\u015flat\u0131ld\u0131",
        L"Roblox bulunamad\u0131!",
        L"Y\u00f6netici olarak \u00e7al\u0131\u015ft\u0131r",
        L"\u00dccretsiz / Free \u2014 Asla para \u00f6demeyin / Never pay for this",
        L"NASIL KULLANILIR",
        L"1- Yeni oyunu a\u00e7 butonuna bas\u0131n",
        L"2- Oyun ekran\u0131nda oynamak istedi\u011finiz sunucuya girin",
        L"3- Tekrardan yeni oyunu a\u00e7 butonuna bas\u0131n",
        L"4- Oyun ekran\u0131 geldi\u011finde yeni a\u00e7\u0131lan Roblox i\u00e7inde hesap de\u011fi\u015ftirin",
        L"5- Arkada\u015f\u0131n\u0131z\u0131n veya istedi\u011finiz sunucuya tekrar girin",
        L"\u0130yi oyunlar!",
        L"Bize Ula\u015f\u0131n",
        L"Kaydedildi."
    },
    // English
    {
        L"English",
        L"ROBLOX MULTI",
        L"LAUNCH NEW GAME",
        L"Running Games",
        L"Clearing locks...",
        L"Launched",
        L"Roblox not found!",
        L"Run as Administrator",
        L"Never pay for this / \u00dccretsiz / Free",
        L"HOW TO USE",
        L"1- Click \"Launch New Game\"",
        L"2- When the game screen opens, join the server you want to play",
        L"3- Click \"Launch New Game\" again",
        L"4- In the newly opened Roblox, switch to a different account",
        L"5- Join your friend or the server you want again",
        L"Good games!",
        L"Contact Us",
        L"Saved."
    },
    // Spanish
    {
        L"Espa\u00f1ol",
        L"ROBLOX MULTI",
        L"NUEVA PARTIDA",
        L"Juegos Activos",
        L"Limpiando bloqueos...",
        L"Lanzado",
        L"Roblox no encontrado!",
        L"Ejecutar como administrador",
        L"Nunca pague / Free",
        L"C\u00d3MO USAR",
        L"1- Haz clic en \"Nueva Partida\"",
        L"2- Cuando se abra el juego, entra al servidor que quieras",
        L"3- Haz clic en \"Nueva Partida\" de nuevo",
        L"4- En el Roblox reci\u00e9n abierto, cambia de cuenta",
        L"5- Vuelve a entrar con tu amigo o al servidor que quieras",
        L"Buenas partidas!",
        L"Cont\u00e1ctanos",
        L"Guardado."
    },
    // German
    {
        L"Deutsch",
        L"ROBLOX MULTI",
        L"NEUES SPIEL",
        L"Aktive Spiele",
        L"Sperren werden entfernt...",
        L"Gestartet",
        L"Roblox nicht gefunden!",
        L"Als Administrator starten",
        L"Niemals bezahlen / Free",
        L"ANLEITUNG",
        L"1- Klicke auf \"Neues Spiel\"",
        L"2- Wenn das Spiel sich \u00f6ffnet, tritt dem gew\u00fcnschten Server bei",
        L"3- Klicke erneut auf \"Neues Spiel\"",
        L"4- Wechsle im neu ge\u00f6ffneten Roblox das Konto",
        L"5- Tritt erneut deinem Freund oder dem gew\u00fcnschten Server bei",
        L"Gute Spiele!",
        L"Kontakt",
        L"Gespeichert."
    },
    // French
    {
        L"Fran\u00e7ais",
        L"ROBLOX MULTI",
        L"NOUVELLE PARTIE",
        L"Jeux Actifs",
        L"Suppression des verrous...",
        L"Lanc\u00e9",
        L"Roblox introuvable!",
        L"Ex\u00e9cuter en administrateur",
        L"Ne payez jamais / Free",
        L"COMMENT UTILISER",
        L"1- Cliquez sur \"Nouvelle Partie\"",
        L"2- Quand le jeu s'ouvre, rejoignez le serveur souhait\u00e9",
        L"3- Cliquez \u00e0 nouveau sur \"Nouvelle Partie\"",
        L"4- Dans le Roblox nouvellement ouvert, changez de compte",
        L"5- Rejoignez \u00e0 nouveau votre ami ou le serveur souhait\u00e9",
        L"Bonnes parties!",
        L"Contactez-nous",
        L"Enregistr\u00e9."
    },
    // Portuguese
    {
        L"Portugu\u00eas",
        L"ROBLOX MULTI",
        L"NOVO JOGO",
        L"Jogos Ativos",
        L"Limpando bloqueios...",
        L"Iniciado",
        L"Roblox n\u00e3o encontrado!",
        L"Executar como administrador",
        L"Nunca pague / Free",
        L"COMO USAR",
        L"1- Clique em \"Novo Jogo\"",
        L"2- Quando o jogo abrir, entre no servidor desejado",
        L"3- Clique em \"Novo Jogo\" novamente",
        L"4- No Roblox rec\u00e9m-aberto, troque de conta",
        L"5- Entre novamente com seu amigo ou no servidor desejado",
        L"Bons jogos!",
        L"Fale Conosco",
        L"Salvo."
    },
    // Italian
    {
        L"Italiano",
        L"ROBLOX MULTI",
        L"NUOVO GIOCO",
        L"Giochi Attivi",
        L"Rimozione blocchi...",
        L"Avviato",
        L"Roblox non trovato!",
        L"Esegui come amministratore",
        L"Non pagare mai / Free",
        L"COME USARE",
        L"1- Clicca su \"Nuovo Gioco\"",
        L"2- Quando il gioco si apre, entra nel server desiderato",
        L"3- Clicca su \"Nuovo Gioco\" di nuovo",
        L"4- Nel Roblox appena aperto, cambia account",
        L"5- Rientra con il tuo amico o nel server desiderato",
        L"Buon divertimento!",
        L"Contattaci",
        L"Salvato."
    }
}};
