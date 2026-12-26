# CRM Assicurazioni Protetti e Sicuri

Applicazione di console in C++ per la gestione di clienti, polizze
(auto, casa, vita) e sinistri di una compagnia assicurativa ficticia.

Progetto del corso **"Programmazione ad alte prestazioni con C++"**
(Master AI Engineering, ProfessionAI).

## Struttura del progetto

| File | Contenuto |
|---|---|
| `Cliente.h` / `Cliente.cpp` | Classe `Cliente` |
| `Polizza.h` / `Polizza.cpp` | Classe base astratta `Polizza` e classi derivate `PolizzaAuto`, `PolizzaCasa`, `PolizzaVita` |
| `Sinistro.h` / `Sinistro.cpp` | Classe `Sinistro` |
| `CRM.h` / `CRM.cpp` | Classe `CRM`: collezioni, ricerche, report, import/export CSV |
| `main.cpp` | Menu testuale e lettura dell'input con controlli |
| `data/` | File CSV di esempio (clienti, polizze, sinistri) |
| `relazione.md` | Relazione breve: classi, decisioni di progettazione, limiti |

## Compilazione

Serve un compilatore C++ (g++). Dalla cartella del progetto:

```bash
g++ -std=c++17 -Wall -o crm main.cpp Cliente.cpp Polizza.cpp Sinistro.cpp CRM.cpp
```

Su Windows con MinGW il comando e' lo stesso; l'eseguibile si chiama `crm.exe`.

### In Visual Studio Code

1. Aprire la cartella del progetto in VS Code.
2. Aprire il terminale integrato (`` Ctrl+` ``).
3. Eseguire il comando di compilazione qui sopra.
4. Eseguire il programma dal terminale (vedi sotto).

## Esecuzione

```bash
./crm
```

Su Windows:

```bash
.\crm.exe
```

> Il programma va eseguito dalla cartella del progetto, perche' i file CSV
> sono letti e scritti nella sottocartella `data/`.

## Esempio di uso

1. All'avvio compare il menu. Scegliere **19** per importare i dati di
   esempio dai file CSV in `data/` (3 clienti, 4 polizze, 3 sinistri).
2. Scegliere **5** per vedere l'elenco delle polizze, con il premio annuo
   calcolato in modo diverso per tipo (auto +10%, casa -5%, vita +20%).
3. Scegliere **11** e inserire la data `2026-12-31` per vedere le polizze
   attive in scadenza entro fine 2026.
4. Scegliere **17** per il report dei totali (premi delle polizze attive e
   importi richiesti dei sinistri).
5. Scegliere **1** per inserire un nuovo cliente, poi **2** per una sua
   polizza. Se l'ID cliente non esiste o l'ID e' gia' usato, il programma
   mostra un errore chiaro e non inserisce nulla.
6. Scegliere **18** per esportare i dati aggiornati nei file CSV.
7. Scegliere **0** per uscire.

## Formato dei file CSV

- Separatore: punto e virgola (`;`), cosi' le virgole dentro descrizioni e
  indirizzi non rompono le colonne.
- Prima riga: intestazione con i nomi dei campi.
- Date in formato `AAAA-MM-GG`.
- Importi con il punto decimale (es. `500.00`).

Esempio (`data/clienti.csv`):

```csv
id;nome;cognome;codice_fiscale;email;telefono
1;Mario;Rossi;RSSMRA80A01F205X;mario.rossi@example.it;3331234567
```

Nota: i campi non devono contenere il carattere `;`, che e' il separatore.
