# Latin script filter: recognition and regression results

The filter removes Cyrillic and recovers some intended words. Many outputs remain misspelled. In a provisional review of 43 historical cases, exact transcript matches increased from 4 to 20; word error rate decreased from 91.7% to 56.3%.

## Reference quality

All 67 historical cases were reviewed against recorder-log context and existing correction notes. Expected wording could be proposed for 43; 24 remain unscored.

Only two references are explicitly user-confirmed: **Submit** in the existing fixture notes and **any channels** in the current conversation. The other 41 references are inferred from surrounding utterances, combined machine transcripts, repeated commands, and the subject being discussed. No direct listening was performed. These scores are provisional, not an independently verified estimate of recognition accuracy across the recordings.

Two Submit references are particularly weak: the isolated `Сатмы.` after “Comment that too” and `Салют.` after “if any operation fails.” They are marked in the reference review. Excluding both changes exact matches from 4/41 to 19/41 (9.8% to 46.3%), close to the full provisional result.

[Every reference and its evidence](script-filter-reference-review.tsv) includes all 67 paths and explains why unscored cases were excluded. Dates serve only to locate evidence; results below are grouped by intended wording.

## Provisional word accuracy

Scoring ignores case and punctuation. Exact match requires the complete expected word sequence. WER is word substitutions, deletions, and insertions divided by the number of reference words. Phonetic spellings such as “Eskijp” for “Escape” count as errors. VAD is one reference word; “B a D” contains three output words.

| Metric on the same 43 clips                | Unrestricted |        Latin |
|-------------------------------------------|-------------:|-------------:|
| Correct complete transcripts              |  4/43 (9.3%) | 20/43 (46.5%) |
| Word errors / reference words              |        44/48 |        27/48 |
| Word error rate                            |        91.7% |        56.3% |
| Currently Cyrillic cases recovered exactly |         0/39 | 16/39 (41.0%) |

Four already-Latin transcripts in this scored subset remain correct. Of its 39 currently Cyrillic transcripts, 16 become correct and 23 remain incorrect against the proposed references.

| Expected wording | Clips | Correct before | Correct with Latin | Without filter  | With Latin      |
|------------------|------:|---------------:|-------------------:|-----------------|-----------------|
| Submit           |     5 |            0/5 |                5/5 | Субмит.         | Submit.         |
| Submit           |     1 |            0/1 |                1/1 | Соплет.         | Submit.         |
| Submit           |     1 |            0/1 |                1/1 | Салют.          | Submit.         |
| Submit           |     1 |            0/1 |                0/1 | Сатмы.          | Subm            |
| Submit           |     3 |            3/3 |                3/3 | Submit / submit | Submit / submit |
| Escape           |     1 |            0/1 |                0/1 | Эскейп.         | Eskaip.         |
| Escape           |     2 |            0/2 |                0/2 | Эскейп.         | Eskape.         |
| Escape           |     5 |            0/5 |                0/5 | Эскейп.         | Eskijp.         |
| any channels     |     1 |            0/1 |                0/1 | Они Ченелс.     | Ani Channelz.   |
| No               |     2 |            0/2 |                2/2 | Ну              | No.             |
| message          |     1 |            0/1 |                0/1 | Массич.         | Massage.        |
| of               |     1 |            0/1 |                0/1 | Оф.             | Off.            |
| VAD              |     1 |            0/1 |                0/1 | Би эй ди.       | B a D           |
| silence          |     1 |            0/1 |                0/1 | Сайленс.        | Sailenz.        |
| audio            |     1 |            0/1 |                0/1 | Одиу.           | O do            |
| Fix it           |     1 |            0/1 |                1/1 | Фикс ит.        | Fix it.         |
| be               |     1 |            0/1 |                0/1 | Пи              | P               |
| OK               |     1 |            0/1 |                1/1 | Окей.           | Ok.             |
| sleeps           |     1 |            0/1 |                0/1 | Слипс.          | Slips.          |
| only             |     1 |            0/1 |                0/1 | Оли.            | Oli.            |
| rule             |     1 |            0/1 |                0/1 | Кроль.          | R.              |
| Update           |     1 |            0/1 |                1/1 | Апдейт.         | Update.         |
| Strange          |     1 |            0/1 |                1/1 | Стрэндж.        | Strange.        |
| Brilliant        |     1 |            0/1 |                0/1 | Плент.          | PN.             |
| Hmm              |     1 |            0/1 |                1/1 | Хм              | Hmm             |
| Yes or no        |     1 |            1/1 |                1/1 | Yes or no.      | Yes or no.      |
| how              |     1 |            0/1 |                0/1 | Хау.            | Hao.            |
| fork             |     1 |            0/1 |                0/1 | Фолк.           | Fock.           |
| a small          |     1 |            0/1 |                1/1 | А смол.         | A small         |
| back             |     1 |            0/1 |                0/1 | Так.            | tak             |
| Script           |     1 |            0/1 |                1/1 | Скрипт.         | Script.         |

## All historical Cyrillic cases

The 67 recordings were selected because the recorder had previously produced Cyrillic. With the current CPU test server, 62 reproduce Cyrillic and five already produce Latin.

With Latin enabled:

- All 62 Cyrillic outputs become free of Cyrillic.
- Nine become empty; emptiness is not counted as correct recognition.
- 53 become nonempty Latin text; this count is not a word-accuracy score.
- All five already-Latin outputs remain unchanged.

The 24 unscored cases include all nine empty outputs, ambiguous isolated sounds, unrelated surrounding conversations, uncertain technical wording, and one already-Latin output. Their exclusion can bias the provisional accuracy score; no full-corpus WER is established.

[All 67 before/after transcripts](script-filter-cyrillic-results.tsv).

## Preservation of existing Latin transcripts

**Enabling the Latin filter changed 0 of 1,034 already-Latin transcripts:** 30 from the existing fixtures, five from the historical Cyrillic selections, and 999 from the additional recordings. Existing recognition errors also remained unchanged.

The additional recordings contained one Cyrillic result, which became empty. Across all 1,097 inputs, no Cyrillic or Greek remained in the Latin-restricted output.

The 1,000 additional recordings were systematically spaced through 8,282 eligible, chronologically sorted logged recordings, excluding the previously tested paths and source clips already represented in fixtures. They were not selected using human reference transcripts.

[All 1,000 comparisons](script-filter-control-results.tsv) · [All 30 fixture comparisons](script-filter-fixture-results.tsv).

## Conditions

Each input was sent twice to the isolated CPU test server on port 18082 using `/var/lib/parakeet/models/ultra-q8_0.gguf` and the complete configured boosts unchanged. Only the multipart field `allowed_scripts=Latin` differed. The comparison measures enabling the filter within the experimental server; it does not compare the installed live server against the experimental binary.

The 1,097 inputs produced 2,194 transcription requests in these three comparisons. Fixture WAVs were used unchanged. This was an ASR transcript comparison, not a VAD or turn-ending test. The test server remains running.
