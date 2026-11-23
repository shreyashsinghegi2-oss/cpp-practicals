# Practical 11: CSV Student Records Using File I/O

**Question.** Implement a CSV reader/writer using fstream to store and retrieve student records. Demonstrate seekg(), seekp(), tellg() and tellp().

**Aim.** To practise persistent storage, structured records, file modes and file-position operations.

## What was done
- `Student` record: id, name, marks. CSV format: header `id,name,marks`, one record per line.
- `writeCsv` checks that the file opened and that writing succeeded.
- `readCsv` skips the header, validates every line, and reports malformed lines instead of crashing.
- `positionDemo()` shows `tellg/seekg` (get position) and `tellp/seekp` (put position) on a separate file, as the manual suggests.

## Build and run
```bash
cd practical-11 && make -C .. practical-11/app && ./app
```

## Sample output
```text
Wrote 3 records to students.csv
line 5: malformed, skipped (104,Broken)
line 6: bad number, skipped (105,Neha,abc)

Read back 3 valid records:
ID    Name        Marks
101   Asha        88.5
102   Ravi        72
103   Meera       91.25

--- seekg / tellg (GET position: used for reading) ---
tellg at start: 0
read 'A', tellg now: 1
after seekg(5) read 'F', tellg: 6
after seekg(-2, end) read 'I'

--- seekp / tellp (PUT position: used for writing) ---
tellp at start: 0
after writing 'xyz' at seekp(3), tellp: 6
file now contains: ABCxyzGHIJ
(a stream has two positions: the get position and the put position)
```

### Generated CSV
See `sample_students.csv` (three valid records plus two deliberately bad lines used to test error handling).

## Result / Observation
Three valid records were read back; the two malformed lines were reported and skipped. `seekg(5)` read `F`, `seekg(-2, end)` read `I`, and writing `xyz` after `seekp(3)` changed the file to `ABCxyzGHIJ`.

## Notes
A stream has two separate positions: the **get** position (reading: `tellg`, `seekg`) and the **put** position (writing: `tellp`, `seekp`). CSV is text, so raw struct bytes are not used.

_Screenshots: add a screenshot of your own run of this program here before submission._
