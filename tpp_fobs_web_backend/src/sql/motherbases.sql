CREATE TABLE IF NOT EXISTS motherbases (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    motherbaseid INTEGER UNSIGNED UNIQUE,
    fobindex INTEGER UNSIGNED,
    ownerplayerid INTEGER UNSIGNED,
    areaid INTEGER UNSIGNED,
    constructparam INTEGER UNSIGNED,
    platformcount INTEGER UNSIGNED,
    securityrank INTEGER UNSIGNED
)