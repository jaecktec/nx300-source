


PRAGMA foreign_keys = ON; BEGIN TRANSACTION;




CREATE TABLE Properties (
    key TEXT not null,
    value TEXT not null,
    readonly INTEGER check(readonly between 0 and 1) not null,
    configxml INTEGER check(readonly between 0 and 1) DEFAULT 0 not null,

    unique(key) ,
CHECK(1) );

COMMIT;


