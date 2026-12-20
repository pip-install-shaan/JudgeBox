#!/bin/bash

set -euo pipefail

# Locate the project directory.
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
cd "$PROJECT_ROOT"

DB_NAME="${DB_NAME:-judgebox}"

# Check PostgreSQL tools.
for tool in psql createdb; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "ERROR: Required PostgreSQL tool '$tool' is not installed."
        exit 1
    fi
done

echo "Initializing JudgeBox database: $DB_NAME"

# Create database if it does not exist.
if ! psql -d postgres -v ON_ERROR_STOP=1 \
    -v db_name="$DB_NAME" -tAc \
    "SELECT 1 FROM pg_database WHERE datname = :'db_name'" | grep -q 1; then
    createdb "$DB_NAME"
fi

# Create migration tracking table.
psql -v ON_ERROR_STOP=1 -d "$DB_NAME" -c "
CREATE TABLE IF NOT EXISTS schema_migrations (
    version VARCHAR(255) PRIMARY KEY,
    applied_at TIMESTAMPTZ NOT NULL DEFAULT CURRENT_TIMESTAMP
);
"

# Apply pending migrations.
for migration in "$SCRIPT_DIR"/migrations/*.sql; do
    version="$(basename "$migration")"

    applied=$(psql -v ON_ERROR_STOP=1 -d "$DB_NAME" -tAc \
        "SELECT 1 FROM schema_migrations WHERE version='$version'")

    if [ "$applied" = "1" ]; then
        echo "Skipping already applied migration: $version"
        continue
    fi

    echo "Applying migration: $version"

    psql -1 -v ON_ERROR_STOP=1 -d "$DB_NAME" \
        -f "$migration" \
        -c "INSERT INTO schema_migrations (version) VALUES ('$version');"
done

# Load sample data.
echo "Loading sample data..."

psql -v ON_ERROR_STOP=1 -d "$DB_NAME" \
    -f "$SCRIPT_DIR/seeds/001_sample_data.sql"

echo "JudgeBox database initialized successfully!"
