# Instalace NuvioTpk40 Fork na Samsung UE50RU7092 (fork V2.4.1)

Balíček z CI artefaktu `NuvioTpk40-<sha>` (workflow „TPK40 Legacy (fork)“)
je **nepodepsaný** — podepisuje se per-DUID až při instalaci. Přímá
instalace bez podpisu na TV nepůjde.

## Identita a souběh s původním Nuvio Legacy

Od V2.4.1 má fork vlastní identitu: balíček i appid **`NuvioTV002.NuvioFork`**,
název v launcheru **Nuvio Legacy Fork**. Původní Nuvio Legacy
(`NuvioTV002.Nuvio`) zůstane nainstalované i s daty; Tizen drží data
odděleně podle appid, takže fork se přihlásí vlastním účtem a nic
nesdílí ani nepřepisuje. Starší fork balíčky V2.4 (se stejným ID jako
upstream) na TV **neinstalovat** — přepsaly by původní aplikaci.

## Požadavky

- TV v **Developer Mode** (Zapnout v Apps → Developer Mode; TV se může
  restartovat a odhlásit z účtu Samsung — záloha přihlášení předem).
- PC a TV ve stejné síti; znát IP adresu TV.
- Nástroj **Apps2Samsung** (portál `github.com/Apps2Samsung/Apps2Samsung`):
  při připojení zobrazí DUID, model a verzi Tizen — tím se zároveň ověří
  předpoklady o zařízení (očekáváno Tizen 5.0).

## Postup

1. Ověřit SHA-256 staženého `.tpk` proti `build-info.txt` v artefaktu
   (`sha256sum Nuvio-*.tpk`).
2. V Apps2Samsung vybrat balíček `Nuvio-<verze>-NuvioTpk40.tpk` (ne 60/65/
   Tpk — ty jsou pro novější Tizen a na 5.0 nenainstalují).
3. Instalovat; aplikace podepíše balíček certifikátem pro DUID této TV.
   Chyba instalace **118014** znamená balíček s privilegiem `drminfo` —
   náš balíček ho nedeklaruje; pokud se objeví, jde o špatný soubor.
4. Spustit Nuvio z apps TV; přihlásit účtem Nuvio (QR). Data profilu,
   historie a nastavení se načtou z účtu; lokální data aplikace zůstávají
   v jejím datovém adresáři.

## Ověření po instalaci

- Log aplikace obsahuje `[fork] build Brabal01 fork-v2.4`,
  `[gl] GL_RENDERER=...`, `[perfil] tpk mem=...` a případně
  `[gpu-nivel] Samsung legado: ...` — zapsat do checklistu
  (`TV_TEST_CHECKLIST.md`).
- Nastavení > Aparência: volba tématu reaguje okamžitě; ve stejné síti
  zkontrolovat `[lat]` řádky v logu při navigaci.

## Aktualizace a rollback

- **Auto-aktualizace v aplikaci** je pro fork buildy přesměrovaná na
  releases tohoto repozitáře (`NV_FORK`); dokud fork nevydá release
  s `libnuvio-<verze>-tpk40-arm.so`, karta aktualizace se neukáže —
  což je bezpečné chování (žádné tiché nahrazení upstream buildem).
- Než bude aktualizace přes .so ověřená na TV, **nepublikovat** fork
  release s těmito přílohami bez testu instalace (viz checklist).
- Rollback/odinstalace: fork je samostatná aplikace, takže se dá
  odinstalovat v Apps2Samsung (`uninstall NuvioTV002.NuvioFork --tv <IP>`)
  nebo v TV bez zásahu do původního Nuvio Legacy. Návrat k původní
  aplikaci = prostě spustit původní Nuvio Legacy v launcheru.
- Vypnutí fork optimalizací bez odinstalace: Nastavení (Idle pacing Off,
  Partida legada Off, téma Classic) nebo soubory `sem-idlecap` /
  `fork-tema.txt` v datové složce aplikace.
