-- Keep a log of any SQL queries you execute as you solve the mystery.

SELECT * FROM crime_scene_reports;
--Theft of the CS50 duck took place at 10:15am at the Humphrey Street bakery. Interviews were conducted today
--with three witnesses who were present at the time – each of their interview transcripts mentions the bakery.


SELECT transcript FROM interviews WHERE transcript LIKE '%bakery%';
--| Sometime within ten minutes of the theft, I saw the thief get into a car in the bakery parking lot and drive away. If you have security footage from
--the bakery parking lot, you might want to look for cars that left the parking lot in that time frame.                               | 28  |
--| I don't know the thief's name, but it was someone I recognized. Earlier this morning, before I arrived at Emma's bakery, I was walking by the ATM on
--Leggett Street and saw the thief there withdrawing some money.                                  | 28  |
--| As the thief was leaving the bakery, they called someone who talked to them for less than a minute. In the call, I heard the thief say that they
--were planning to take the earliest flight out of Fiftyville tomorrow. The thief then asked the person on the other end of the phone to purchase the
--flight ticket. | 28  |


SELECT hour,minute,activity,license_plate FROM bakery_security_logs WHERE day = 28 AND  month = 7;.
--| 10   | 16     | exit     | 5P2BI95       |
--| 10   | 18     | exit     | 94KL13X       |
--| 10   | 18     | exit     | 6P58WS2       |
--| 10   | 19     | exit     | 4328GD8       |
--| 10   | 20     | exit     | G412CB7       |
--| 10   | 21     | exit     | L93JTIZ       |
--| 10   | 23     | exit     | 322W7JE       |
--| 10   | 23     | exit     | 0NTHK55       |


 SELECT account_number,atm_location,transaction_type,amount
 FROM atm_transactions WHERE year = 2023 AND month = 7 AND day = 28 AND atm_location LIKE '%Leggett%' AND transaction_type LIKE '%withdraw%';
+----------------+----------------+------------------+--------+
| account_number |  atm_location  | transaction_type | amount |
+----------------+----------------+------------------+--------+
| 28500762       | Leggett Street | withdraw         | 48     |
| 28296815       | Leggett Street | withdraw         | 20     |
| 76054385       | Leggett Street | withdraw         | 60     |
| 49610011       | Leggett Street | withdraw         | 50     |
| 16153065       | Leggett Street | withdraw         | 80     |
| 25506511       | Leggett Street | withdraw         | 20     |
| 81061156       | Leggett Street | withdraw         | 30     |
| 26013199       | Leggett Street | withdraw         | 35     |
+----------------+----------------+------------------+--------+



SELECT * FROM people WHERE id IN(
SELECT person_id FROM bank_accounts WHERE account_number IN (
 SELECT account_number FROM atm_transactions WHERE year = 2023 AND month = 7 AND day = 28 AND atm_location
  LIKE '%Leggett%' AND transaction_type LIKE '%withdraw%'));
+--------+---------+----------------+-----------------+---------------+
|   id   |  name   |  phone_number  | passport_number | license_plate |
+--------+---------+----------------+-----------------+---------------+
| 395717 | Kenny   | (826) 555-1652 | 9878712108      | 30G67EN       |
| 396669 | Iman    | (829) 555-5269 | 7049073643      | L93JTIZ       |
| 438727 | Benista | (338) 555-6650 | 9586786673      | 8X428L0       |
| 449774 | Taylor  | (286) 555-6063 | 1988161715      | 1106N58       |
| 458378 | Brooke  | (122) 555-4581 | 4408372428      | QX4YZN3       |
| 467400 | Luca    | (389) 555-5198 | 8496433585      | 4328GD8       |
| 514354 | Diana   | (770) 555-1861 | 3592750733      | 322W7JE       |
| 686048 | Bruce   | (367) 555-5533 | 5773159633      | 94KL13X       |
+--------+---------+----------------+-----------------+---------------+



SELECT caller,receiver FROM phone_calls WHERE caller IN ( SELECT phone_number FROM people WHERE id IN(
SELECT person_id FROM bank_accounts WHERE account_number IN (
 SELECT account_number FROM atm_transactions WHERE year = 2023 AND month = 7 AND day = 28 AND atm_location
  LIKE '%Leggett%' AND transaction_type LIKE '%withdraw%'))) AND day  = 28 AND duration < 60;
--phone calls from  people in the table above
+----------------+----------------+
|     caller     |    receiver    |
+----------------+----------------+
| (367) 555-5533 | (375) 555-8161 |
| (286) 555-6063 | (676) 555-6554 |
| (770) 555-1861 | (725) 555-3243 |
| (826) 555-1652 | (066) 555-9701 |
| (338) 555-6650 | (704) 555-2131 |
+----------------+----------------+

--THUS , we suspect the following: Bruce, Taylor, Dianna, Kenny and Benista
+--------+---------+----------------+-----------------+---------------+
|   id   |  name   |  phone_number  | passport_number | license_plate |
+--------+---------+----------------+-----------------+---------------+
| 395717 | Kenny   | (826) 555-1652 | 9878712108      | 30G67EN       |
| 438727 | Benista | (338) 555-6650 | 9586786673      | 8X428L0       |
| 449774 | Taylor  | (286) 555-6063 | 1988161715      | 1106N58       |
| 514354 | Diana   | (770) 555-1861 | 3592750733      | 322W7JE       |
| 686048 | Bruce   | (367) 555-5533 | 5773159633      | 94KL13X       |
+--------+---------+----------------+-----------------+---------------+
--| 10   | 16     | exit     | 5P2BI95       |
--| 10   | 18     | exit     | 94KL13X       |
--| 10   | 18     | exit     | 6P58WS2       |
--| 10   | 19     | exit     | 4328GD8       |
--| 10   | 20     | exit     | G412CB7       |
--| 10   | 21     | exit     | L93JTIZ       |
--| 10   | 23     | exit     | 322W7JE       |
--| 10   | 23     | exit     | 0NTHK55       |
-- then we look at the license plates and we find that: Bruce or Diana did it
+--------+---------+----------------+-----------------+---------------+
|   id   |  name   |  phone_number  | passport_number | license_plate |
+--------+---------+----------------+-----------------+---------------+
| 514354 | Diana   | (770) 555-1861 | 3592750733      | 322W7JE       |
| 686048 | Bruce   | (367) 555-5533 | 5773159633      | 94KL13X       |
+--------+---------+----------------+-----------------+---------------+
 -- then we look at flights on 29 on july

SELECT * from flights WHERE  year = 2023 AND month = 7 AND day = 29
AND origin_airport_id = (SELECT id FROM airports WHERE city  LIKE '%fiftyville%') ;
+----+-------------------+------------------------+------+-------+-----+------+--------+
| id | origin_airport_id | destination_airport_id | year | month | day | hour | minute |
+----+-------------------+------------------------+------+-------+-----+------+--------+
| 18 | 8                 | 6                      | 2023 | 7     | 29  | 16   | 0      |
| 23 | 8                 | 11                     | 2023 | 7     | 29  | 12   | 15     |
| 36 | 8                 | 4                      | 2023 | 7     | 29  | 8    | 20     |
| 43 | 8                 | 1                      | 2023 | 7     | 29  | 9    | 30     |
| 53 | 8                 | 9                      | 2023 | 7     | 29  | 15   | 20     |
+----+-------------------+------------------------+------+-------+-----+------+--------+

--we only take the first flight:
+----+-------------------+------------------------+------+-------+-----+------+--------+
| id | origin_airport_id | destination_airport_id | year | month | day | hour | minute |
+----+-------------------+------------------------+------+-------+-----+------+--------+
| 36 | 8                 | 4                      | 2023 | 7     | 29  | 8    | 20     |
+----+-------------------+------------------------+------+-------+-----+------+--------+
-- he will fly to :
SELECT * FROM airports WHERE id = 4;
+----+--------------+-------------------+---------------+
| id | abbreviation |     full_name     |     city      |
+----+--------------+-------------------+---------------+
| 4  | LGA          | LaGuardia Airport | New York City |
+----+--------------+-------------------+---------------+

SELECT * FROM passengers WHERE flight_id = 36;
+-----------+-----------------+------+
| flight_id | passport_number | seat |
+-----------+-----------------+------+
| 36        | 7214083635      | 2A   |
| 36        | 1695452385      | 3B   |
| 36        | 5773159633      | 4A   | ***
| 36        | 1540955065      | 5C   |
| 36        | 8294398571      | 6C   |
| 36        | 1988161715      | 6D   |
| 36        | 9878712108      | 7A   |
| 36        | 8496433585      | 7B   |
+-----------+-----------------+------+

-- THUS the theif is BRUCE

-- the one that helped him has the number (375) 555-8161:
SELECT name,passport_number FROM people WHERE phone_number = '(375) 555-8161';
+-------+-----------------+
| name  | passport_number |
+-------+-----------------+
| Robin | NULL            |
+-------+-----------------+

--ROBIN helped him
--DONE!


 -- ALTERNATIVE:
-- The Thief:
SELECT people.name
FROM people
WHERE people.id IN (
    -- Get Licence Plates to person IDs
    SELECT people.id
    FROM people
    WHERE people.license_plate IN (
        SELECT license_plate
        FROM bakery_security_logs
        WHERE year = 2023 AND month = 7 AND day = 28 AND hour = 10
        AND minute >= 15 AND minute <=25
        AND activity = "exit"
    )
)
AND people.id IN (
    -- Get phone numbers to IDs
    SELECT people.id
    FROM people
    WHERE people.phone_number IN (
        SELECT caller
        FROM phone_calls
        WHERE year = 2023 AND month = 7 AND day = 28
        AND duration < 60
    )
)
AND people.id IN (
    -- Get account number to people IDs
    SELECT people.id
    FROM people
    WHERE people.id IN (
        SELECT person_id
        FROM bank_accounts
        WHERE account_number IN (
            SELECT account_number
            FROM atm_transactions
            WHERE year = 2023 AND month = 7 AND day = 28
            AND atm_location = "Leggett Street"
            AND transaction_type = "withdraw"
            ORDER BY amount
        )
    )
)
AND people.id IN (
    -- Get Passport Numbers to people IDs
    SELECT people.id
    FROM people
    WHERE people.passport_number IN (
        SELECT passengers.passport_number
        FROM people
        JOIN passengers
        ON people.passport_number = passengers.passport_number
        JOIN flights
        ON passengers.flight_id = flights.id
        WHERE flights.year = 2023
        AND flights.month = 7 AND flights.day = 29
        AND flights.hour = 8  AND flights.minute = 20
        ORDER BY passengers.passport_number
    )
);


-- The Destination
SELECT DISTINCT airports.city
FROM flights
JOIN airports
ON airports.id = (
	SELECT flights.destination_airport_id
    FROM people
    JOIN passengers
    ON people.passport_number = passengers.passport_number
    JOIN flights
    ON passengers.flight_id = flights.id
    WHERE flights.year = 2023
    AND flights.month = 7 AND flights.day = 29
    AND people.name = "Your thief name here"
);


-- The Accomplace:
SELECT people.name
FROM people
WHERE people.phone_number IN (
	SELECT receiver
	FROM phone_calls
	WHERE year = 2023 AND month = 7 AND day = 28
	AND duration < 60
	AND caller = (
	SELECT people.phone_number
        FROM people
        WHERE people.name = "Place your thief name here"
    )
);
