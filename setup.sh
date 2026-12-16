#!/usr/bin/env bash
set -euo pipefail

project_dir="$(cd -- "$(dirname -- "$0")" && pwd)"

if ! command -v psql >/dev/null 2>&1 && [[ -x /opt/homebrew/opt/postgresql@18/bin/psql ]]; then
    export PATH="/opt/homebrew/opt/postgresql@18/bin:$PATH"
fi

for command in pg_isready psql createdb cmake; do
    if ! command -v "$command" >/dev/null 2>&1; then
        printf 'Не найдена команда %s. Проверьте зависимости в README.md.\n' "$command" >&2
        exit 1
    fi
done

export PGDATABASE="${PGDATABASE:-medicine_cabinet}"

if ! pg_isready -q; then
    if [[ -z "${PGHOST:-}${PGHOSTADDR:-}${PGSERVICE:-}" ]] && command -v brew >/dev/null 2>&1; then
        brew services start postgresql@18
        for attempt in {1..10}; do
            if pg_isready -q; then
                break
            fi
            sleep 1
        done
    fi
    if ! pg_isready; then
        echo 'PostgreSQL недоступен. Запустите сервер или проверьте настройки подключения.' >&2
        exit 1
    fi
fi

exists="$(psql -XAt -d postgres -v ON_ERROR_STOP=1 -v db_name="$PGDATABASE" <<'SQL'
SELECT 1 FROM pg_database WHERE datname = :'db_name';
SQL
)"

if [[ "$exists" != 1 ]]; then
    createdb --maintenance-db=postgres -- "$PGDATABASE"
fi

psql -X -v ON_ERROR_STOP=1 -f "$project_dir/init.sql"
"$project_dir/build.sh"
printf 'База %s подготовлена. Запуск приложения: ./run.sh\n' "$PGDATABASE"
