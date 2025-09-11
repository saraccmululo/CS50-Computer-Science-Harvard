--n 1.sql, write a SQL query to list the names of all songs in the database.
--Your query should output a table with a single column for the name of each song.
SELECT name FROM songs;

--In 2.sql, write a SQL query to list the names of all songs in increasing order of tempo.
--Your query should output a table with a single column for the name of each song.
SELECT name FROM songs ORDER BY tempo;

--In 3.sql, write a SQL query to list the names of the top 5 longest songs, in descending order of length.
--Your query should output a table with a single column for the name of each song.
SELECT name FROM songs ORDER BY duration_ms DESC LIMIT 5;


--In In 4.sql, write a SQL query that lists the names of any songs that have danceability, energy, and valence greater than 0.75.
--Your query should output a table with a single column for the name of each song.
SELECT name FROM songs WHERE danceability >0.75 AND energy >0.75 AND valence >0.75;


--In 5.sql, write a SQL query that returns the average energy of all the songs.
--Your query should output a table with a single column and a single row containing the average energy.
    SELECT AVG(energy) FROM songs;


--In 6.sql, write a SQL query that lists the names of songs that are by Post Malone.
--Your query should output a table with a single column for the name of each song.
--You should not make any assumptions about what Post Malone’s artist_id is.
SELECT name FROM songs WHERE artist_id=
    (SELECT id FROM artists WHERE name="Post Malone");
--OR SELECT name FROM songs JOIN artists ON songs.artist_id=artists.id WHERE artists.name="Post Malone";


--In 7.sql, write a SQL query that returns the average energy of songs that are by Drake.
--Your query should output a table with a single column and a single row containing the average energy.
--You should not make any assumptions about what Drake’s artist_id is.
SELECT AVG(energy) FROM songs WHERE artist_id =
(SELECT id FROM artists WHERE name="Drake");


--In 8.sql, write a SQL query that lists the names of the songs that feature other artists.
--Songs that feature other artists will include “feat.” in the name of the song.
--Your query should output a table with a single column for the name of each song.
SELECT name FROM songs WHERE name LIKE '%feat.%';


Answers:
I could characterize their audio aura by querying the energy, valence and danceability
average of all songs with the following command:

SELECT
  AVG(energy) AS avg_energy,
  AVG(valence) AS avg_valence,
  AVG(danceability) AS avg_danceability
FROM songs;

This resulted in higher danceability (0.71) and energy (0.65) and lower valence rate(0.48), which would translate into an orange aura.
This type of listener tends to be a rebellious and bold type, in need of high energy and confifence boosting sounds but emotinally negative and sad.

However, this way of calculating the listener aura could not be very representative because it gathers information about multiple users instead of an individual.
A better way of doing that would be to personalize this query for each user by calculating the average of energy, valence and danceability of the songs a particular user listened to during that year.

