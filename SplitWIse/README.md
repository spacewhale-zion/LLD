# Splitwise Low-Level Design

This folder contains the models and split strategies for a group expense-sharing system, along with its class diagram.

## Design Overview

- `User` represents a participant with a name, ID, and email address.
- `Group` keeps track of its members and expenses.
- `Expense` records who paid, the total amount, and the associated splits.
- `Split` represents a participant's share. `EqualSplit`, `ExactSplit`, and `PercentSplit` provide split-specific models.
- `ISplitStrategy` defines validation and calculation behavior for equal, exact-amount, and percentage splits.
- `SplitType` lists the supported split types.

## Class Diagram

See [splitwiseLLD.png](splitwiseLLD.png).

## Source Files

- [User model](models/User.h)
- [Group model](models/Group.h)
- [Expense model](models/Expense.h)
- [Split models](models/Split.h)
- [Split strategies](Strategys/ISplitStrategy.h)
- [Split type enum](enums/SplitType.h)

## Build and Run

This folder currently contains model and strategy definitions but no `main.cpp` entry point or runnable demo. Add a program entry point to exercise the design before building it as an application.
