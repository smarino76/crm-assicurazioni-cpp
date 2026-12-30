# CRM Assicurazioni — Protetti e Sicuri

Applicazione di console in C++17 per la gestione di un piccolo CRM assicurativo: clienti, polizze (auto, casa, vita), sinistri e appuntamenti, con persistenza su file CSV.

## Struttura dei file

```text
crm-assicurazioni-cpp/
├── main.cpp              Menu di console e lettura/validazione dell'input
├── Cliente.h/.cpp        Classe Cliente
├── Polizza.h/.cpp        Classe astratta Polizza e derivate Auto, Casa, Vita
├── Sinistro.h/.cpp       Classe Sinistro e suoi stati
├── Appuntamento.h/.cpp   Classe Appuntamento
├── CRM.h/.cpp            Gestione dei dati, ricerche, report e CSV
├── CHECKLIST.md          Checklist della consegna e piano di correzione
├── relazione.md          Relazione del progetto
└── data/
    ├── clienti.csv       Dati di esempio dei clienti
    ├── polizze.csv       Dati di esempio delle polizze
    ├── sinistri.csv      Dati di esempio dei sinistri
    └── appuntamenti.csv  Dati di esempio degli appuntamenti
```

## Compilazione

Dalla cartella principale del progetto:

```bash
g++ -std=c++17 -Wall -Wextra -o crm main.cpp Cliente.cpp Polizza.cpp Sinistro.cpp Appuntamento.cpp CRM.cpp
```

## Esecuzione

```bash
./crm
```

Il programma va eseguito dalla cartella principale del progetto, perché i file CSV sono cercati con percorsi relativi (`data/...`).

All'avvio i quattro file CSV in `data/` vengono **caricati automaticamente** (clienti, polizze, sinistri, appuntamenti, in quest'ordine). Se un file manca o non è leggibile, il programma mostra un avviso e continua con i dati caricati. All'uscita con l'opzione `0` i quattro file vengono **salvati automaticamente**. Non è quindi necessario importare manualmente i dati a ogni avvio: le opzioni `18` e `19` restano disponibili per esportare o reimportare i CSV in qualsiasi momento durante la sessione.

## Menu principale

```text
 1. Inserisci cliente
 2. Inserisci polizza
 3. Inserisci sinistro
 4. Elenco clienti
 5. Elenco polizze
 6. Elenco sinistri
 7. Cerca cliente per nome o cognome
 8. Polizze di un cliente
 9. Polizze per tipo
10. Polizze per stato
11. Polizze in scadenza entro una data
12. Sinistri per stato
13. Cambia stato polizza
14. Cambia stato sinistro
15. Report: clienti con polizze attive
16. Report: sinistri aperti
17. Report: totali
18. Esporta CSV (clienti, polizze, sinistri, appuntamenti)
19. Importa CSV (clienti, polizze, sinistri, appuntamenti)
20. Modifica cliente
21. Elimina cliente
22. Inserisci appuntamento
23. Elenco appuntamenti
24. Appuntamenti di un cliente
 0. Esci
```

Note sulle opzioni principali:

- La ricerca (opzione 7) confronta nome **o** cognome senza distinguere maiuscole e minuscole.
- La modifica di un cliente (opzione 20) mostra i dati attuali e permette di lasciare vuoto un campo per mantenerlo; ID e codice fiscale non si modificano.
- L'eliminazione di un cliente (opzione 21) chiede conferma e viene rifiutata se il cliente ha polizze o appuntamenti collegati, indicando quanti sono.
- L'inserimento di una polizza mostra il premio annuo calcolato in base al tipo (auto +10%, casa -5%, vita +20% rispetto al premio base).

## Esempio di uso

1. Compilare ed eseguire `./crm`: i dati di esempio vengono caricati automaticamente e il programma conferma quanti record ha letto da ciascun file.
2. Scegliere `4` per l'elenco dei clienti di esempio, oppure `23` per gli appuntamenti.
3. Scegliere `7` e scrivere `rossi` (anche in minuscolo) per trovare il cliente Rossi; funziona anche cercando per nome, ad esempio `mario`.
4. Scegliere `22` per inserire un nuovo appuntamento indicando ID, ID del cliente, data (`AAAA-MM-GG`), ora (`HH:MM`) e descrizione.
5. Scegliere `0` per uscire: i dati aggiornati vengono salvati automaticamente nei quattro CSV.
6. Riavviando il programma, le modifiche sono già presenti grazie al caricamento automatico.

## Formato dei file CSV

- Separatore di campo: punto e virgola (`;`).
- Prima riga: intestazione con i nomi delle colonne.
- Date nel formato `AAAA-MM-GG`, ore nel formato `HH:MM`, importi con il punto decimale (ad esempio `500.00`).
- I campi di testo non possono contenere `;`: il programma lo rifiuta in inserimento e in modifica.

Colonne dei quattro file:

```text
data/clienti.csv:      id;nome;cognome;codice_fiscale;email;telefono
data/polizze.csv:      id;id_cliente;tipo;data_inizio;data_fine;premio_base;stato;dettaglio
data/sinistri.csv:     id;id_polizza;data;descrizione;importo_richiesto;stato
data/appuntamenti.csv: id;id_cliente;data;ora;descrizione
```

Per le polizze, `tipo` vale `auto`, `casa` o `vita` e `dettaglio` contiene rispettivamente la targa, l'indirizzo o il beneficiario. Gli stati delle polizze sono `attiva`, `scaduta`, `sospesa`, `annullata`; quelli dei sinistri sono `aperto`, `in valutazione`, `approvato`, `rifiutato`, `chiuso`.

Durante l'importazione, le righe con numero di campi errato, valori numerici non validi, tipo sconosciuto o stato non valido vengono segnalate e ignorate, mentre le righe corrette vengono caricate normalmente.
