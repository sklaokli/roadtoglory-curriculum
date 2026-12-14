# Road to Glory Glossary

**Track → Course → Arc → Project**

## Curriculum structure

| Term | Meaning |
| --- | --- |
| **Track** | A learning path in a subject area, such as Foundational C, Linux, or POSN / Competitive Programming. A track can start with one course and grow over time. |
| **Course** | A complete sequence of arcs with a defined starting point and finish. The [Foundational C course](courses/c/SUBJECT.md) has three arcs and 12 projects. |
| **Arc** | A group of three Micro-Projects followed by one Deep Boss. The first three give you skills to use in the fourth. |
| **Project** | One assignment where you build a program, check its behavior, and explain your code. |
| **Micro-Project** | A short project focused on one main skill. Number the Tickets, for example, practices running a loop once per ticket. |
| **Deep Boss** | The final project in an arc. It combines work from the three Micro-Projects in a larger program. Group Booking calls the functions that price, number, and total the tickets. |
| **Module** | A project's materials in the repository. In Foundational C, a module shares its arc's folder. Ticket Fare has a [section in the arc workbook](courses/c/01-control-flow/README.md#ticket-fare) and a source file under `src/`. |

In the **Ticket Booth** arc, you build **Ticket Fare**, **Number the Tickets**,
and **Receipt**, then put the three functions together in **Group Booking**.

## Inside a project

| Term | Meaning |
| --- | --- |
| **Subject** | The assignment specification. It tells you what to build, which inputs and outputs to support, and what counts as passing. In the workbook, look under **Build**. |
| **Guide** | A suggested path through the project. The workbook's **Try it** section gives you the source file and commands to start. |
| **Hint** | A clue you can use when you get stuck. Open **Hints** under the project you're working on. |
| **Milestone** | A checkpoint you can demonstrate, such as getting one fare category to work. |
| **Worked example** | A sample input paired with its expected output. |
| **Check** | A test of one required behavior. An **automated check** runs the program and reports whether it passed. |
| **Edge case** | An input at a boundary or in an unusual state, such as age `0` or an empty inventory. |
| **Optional practice** | An extra task you can try once you've met the required behavior. |
| **Submission** | The files you hand in, such as your source code, README, and any required build or test files. |
| **Self-defense** | A short walkthrough of your own code. Predict the result, run the program, and point to the code that explains what happened. Introduce it to beginners as **Explain Your Code (Self-defense)**. |

For **Ticket Fare**, a milestone is returning `20` for age `12`. A boundary
check uses ages `12` and `13` to verify the switch from `20` to `40`.
