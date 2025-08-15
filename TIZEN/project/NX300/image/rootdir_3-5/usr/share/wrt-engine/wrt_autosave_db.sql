


BEGIN TRANSACTION;



CREATE TABLE AutoSaveIdPasswd (
    address VARCHAR(256) unique not null,
    userId VARCHAR(128) not null,
    passwd VARCHAR(128) not null,
CHECK(1) );

COMMIT;
BEGIN TRANSACTION; CREATE TABLE DB_VERSION_6ece921e8f06cc59fc0b0d3d1d44ee08 (version INT); COMMIT;


