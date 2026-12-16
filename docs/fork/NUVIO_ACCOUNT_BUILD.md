# Build s přihlášením přes účet Nuvio (fork)

Přihlášení a synchronizace účtu Nuvio potřebují v binárce serverovou
konfiguraci (`NUVIO_SUPABASE_URL`, `NUVIO_SUPABASE_ANON_KEY`,
`TV_LOGIN_WEB_BASE_URL`, dále Trakt/Simkl/TMDB klíče). Upstream ji bere
z `local.properties` (mimo git, viz README). Bez ní se aplikace spustí, ale
na přihlašovací obrazovce napíše „Este pacote foi montado sem servidor.“
a účet nejde přihlásit — to je přesně důvod chyby u balíčků z CI.

## Jak dodat konfiguraci do CI (bez commitu do repa)

1. Připravte `local.properties` (stejný soubor jako pro upstream/web projekt,
   řádky `NUVIO_SUPABASE_URL=…`, `NUVIO_SUPABASE_ANON_KEY=…`,
   `TV_LOGIN_WEB_BASE_URL=…`, `TRAKT_CLIENT_ID=…`, `TMDB_API_KEY=…`).
2. V PowerShellu z něj udělejte base64:
   ```powershell
   [Convert]::ToBase64String([IO.File]::ReadAllBytes("C:\cesta\k\local.properties"))
   ```
3. V GitHubu: Settings → Secrets and variables → Actions → New repository
   secret, název **`LOCAL_PROPERTIES_B64`**, hodnota = výstup.
4. Spusťte znovu build (push do master nebo Actions → TPK40 Legacy (fork) →
   Run workflow). Workflow soubor dekóduje do pracovního adresáře runneru
   (necommitne se), ověří povinné klíče a po buildu uvede
   `server_config=configured` v `build-info.txt`. V `.tpk` je konfigurace
   zkompilovaná jako dosud u upstream balíčků.

Bez secretu build proběhne s varováním `::warning::` a v `build-info.txt`
bude `server_config=missing-login-disabled`; takový balíček nedávejte na TV
k přihlášení.

## Runtime fallback bez rekompilace (fork V2.4)

Pokud balíček nemá konfiguraci z buildu, `nuvem_configurar()` zkusí načíst
`nuvem.txt` z datové složky aplikace (`dados_dir()/nuvem.txt`, na TV
graválná): tři řádky — URL Supabase, anon key, base login webu. Lze tam
soubor doručit přes vývojové nástroje Tizen (sdb) po instalaci. Datový
soubor má přednost jen když v binárce není platná konfigurace.
