CREATE TABLE IF NOT EXISTS storage_places (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    name text NOT NULL UNIQUE CHECK (name <> '')
);

CREATE TABLE IF NOT EXISTS medicines (
    id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    name text NOT NULL CHECK (name <> ''),
    quantity integer NOT NULL CHECK (quantity >= 0),
    place_id integer NOT NULL REFERENCES storage_places (id)
);
