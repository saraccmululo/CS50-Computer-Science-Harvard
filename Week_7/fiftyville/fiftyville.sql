The THIEF is: Bruce
The city the thief ESCAPED TO: New York City
The ACCOMPLICE is: Robin

-- Keep a log of any SQL queries you execute as you solve the mystery.

--STEP 1) FIND out more information about the crime by querying the description column in the crime_scene_reports table:
SELECT description FROM crime_scene_reports WHERE month = 7 AND day = 28 AND street="Humphrey Street";
---Theft took place at the bakery at 10:15am

--STEP 2) READ the transcript of the interviews:
SELECT transcript, name FROM interviews WHERE year=2024 month=7 AND day=28 AND transcript LIKE '%bakery%';
--Barbara: check the bakery parking security footage 10min after the theft for cars leaving location.
--Ruth: saw thief withdrawing money at ATM Leggett Street
--Eugene: Heard thief over the phone talking about getting the earliest flight out of FiftyVille tomorrow

--STEP 3) CHECK Bakery Security Logs for car license plate leaving around hour 10:
SELECT bakery_security_logs.license_plate, bakery_security_logs.activity, people.name
FROM people
JOIN bakery_security_logs ON bakery_security_logs.license_plate=people.license_plate
WHERE year=2024 AND month=7 AND day=28 AND year =2024 AND hour =10 AND minute >=15 AND minute<=25;
--  license_plate | activity |  name   |
--| 5P2BI95       | exit     | Vanessa |
--| 94KL13X       | exit     | Bruce   |
--| 6P58WS2       | exit     | Barry   |
--| 4328GD8       | exit     | Luca    |
--| G412CB7       | exit     | Sofia   |
--| L93JTIZ       | exit     | Iman    |
--| 322W7JE       | exit     | Diana   |
--| 0NTHK55       | exit     | Kelsey  |

--STEP 4) CHECK atm_transactions for withdraw on Legget Street on July 28
SELECT people.name, atm_transactions.account_number FROM people
JOIN bank_accounts ON bank_accounts.person_id=people.id
JOIN atm_transactions ON atm_transactions.account_number=bank_accounts.account_number
WHERE atm_location = 'Leggett Street' AND transaction_type = 'withdraw' AND year = 2024 AND month = 7 AND day = 28;
--name   | account_number |
--| Bruce   | 49610011       |--
--| Diana   | 26013199       |--
--| Brooke  | 16153065       |
--| Kenny   | 28296815       |
--| Iman    | 25506511       |--
--| Luca    | 28500762       |--
--| Taylor  | 76054385       |
--| Benista | 81061156       |


--STEP 5) FIND the list of the callers and receivers
SELECT caller, caller_name, receiver, receiver_name FROM phone_calls WHERE year= 2024 AND month=7 AND day=28 AND year = 2024 AND duration <60;

ALTER TABLE phone_calls ADD COLUMN caller_name TEXT;
ALTER TABLE phone_calls ADD COLUMN receiver_name TEXT;

UPDATE phone_calls
SET caller_name=people.name
FROM people
WHERE phone_calls.caller = people.phone_number;

UPDATE phone_calls
SET receiver_name=people.name
FROM people
WHERE phone_calls.receiver = people.phone_number;
--caller     | caller_name |    receiver    | receiver_name |
--| (130) 555-0289 | Sofia       | (996) 555-8899 | Jack          |
--| (499) 555-9472 | Kelsey      | (892) 555-8872 | Larry         |
--| (367) 555-5533 | Bruce       | (375) 555-8161 | Robin         |--
--| (499) 555-9472 | Kelsey      | (717) 555-1342 | Melissa       |
--| (286) 555-6063 | Taylor      | (676) 555-6554 | James         |
--| (770) 555-1861 | Diana       | (725) 555-3243 | Philip        |--
--| (031) 555-6622 | Carina      | (910) 555-3251 | Jacqueline    |
--| (826) 555-1652 | Kenny       | (066) 555-9701 | Doris         |
--| (338) 555-6650 | Benista     | (704) 555-2131 | Anna          |


--STEP 6) FIND the earliest flight leaving Fiftyville on July 29 2024
SELECT id, hour, minute, origin_airport_id, destination_airport_id from flights
WHERE year=2024 AND month=7 AND day=29 ORDER BY hour ASC LIMIT 1;
--  id | hour | minute | origin_airport_id | destination_airport_id |
--| 36 | 8    | 20     | 8                 | 4                      |

SELECT flights.id,
       orig.city AS origin_city,
       dest.city AS destination_city,
       flights.hour,
       flights.minute
FROM flights
JOIN airports AS orig ON flights.origin_airport_id = orig.id
JOIN airports AS dest ON flights.destination_airport_id = dest.id
WHERE orig.city = 'Fiftyville'
  AND flights.year = 2024
  AND flights.month = 7
  AND flights.day = 29
ORDER BY flights.hour, flights.minute
LIMIT 1;

--id | origin_city | destination_city | hour | minute |
--|36| Fiftyville  | New York City    | 8    | 20     |



--STEP 7) FIND the list of passengers in the New York Flight number
SELECT flights.destination_airport_id, name, phone_number, license_plate FROM people
JOIN passengers ON people.passport_number = passengers.passport_number
JOIN flights ON flights.id=passengers.flight_id
WHERE flights.id=36
ORDER BY flights.hour ASC;
--destination_airport_id |  name  |  phone_number  | license_plate |
--| 4                      | Doris  | (066) 555-9701 | M51FA04       |
--| 4                      | Sofia  | (130) 555-0289 | G412CB7       |
--| 4                      | Bruce  | (367) 555-5533 | 94KL13X       |
--| 4                      | Edward | (328) 555-1152 | 130LD9Z       |
--| 4                      | Kelsey | (499) 555-9472 | 0NTHK55       |
--| 4                      | Taylor | (286) 555-6063 | 1106N58       |
--| 4                      | Kenny  | (826) 555-1652 | 30G67EN       |
--| 4                      | Luca   | (389) 555-5198 | 4328GD8       |

--STEP 8) Bringing all tables together:
SELECT name FROM people
JOIN passengers ON people.passport_number = passengers.passport_number
JOIN flights ON flights.id=passengers.flight_id
WHERE (flights.year=2024 AND flights.month = 7 AND flights.day=29 AND flights.id=36)
AND name IN
(SELECT phone_calls.caller_name FROM phone_calls
    WHERE year= 2024 AND month=7 AND day=28 AND year = 2024 AND duration <60)
AND name IN
(SELECT people.name FROM people
JOIN bank_accounts ON bank_accounts.person_id=people.id
JOIN atm_transactions ON atm_transactions.account_number=bank_accounts.account_number
WHERE atm_location = 'Leggett Street' AND transaction_type = 'withdraw' AND year = 2024 AND month = 7 AND day = 28)
AND name IN
(SELECT people.name FROM people
JOIN bakery_security_logs ON bakery_security_logs.license_plate=people.license_plate
WHERE year=2024 AND month=7 AND day=28 AND year =2024 AND hour =10 AND minute >=15 AND minute<=25);

