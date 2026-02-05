*This project has been created as part of the 42 curriculum by tpanou-d.*

# Philosophers

## Description

Philosophers, a round a table, and a bowl of spaghetti. Sprinkle it with some death by starvation, and tah-dah! You've got yourself the famous **Dining Philosophers problem**, a classical synchronization and concurrency problem 
created by Edsger W. Dijkstra.

### The backstory

In this morbid universe, philosophers have come to the final conclusion the only life worth living is one where you simply think, eat, sleep, and repeat. Indeed, what else would matter ?
Friends, family, exploring the world ? We don't do that here. We just philosophy. And what does philosophy rimes with? Spaghetti. Philosophers have therefore trivially concluded that only the optimal food for their big thinking brains are spaghettis,
and that's it. Ready to live this exiting life for the rest of there exitence, all the philosophers gather around a round table with one very VERY big bowl of spaghettis to sustains all those hungry minds. Each philosophers brought their fork, but one problem arises quickly:
who in the world eats spaghettis with one single fork? This would be a cardinal sin, and our philosophers would rather die than do such infamy. Two forks is the way to go in order to eat those succulent spaghettis. However, given that we have only one
fork per philosopher, what do we do? Do each philosophers go back home to bring a second fork? Nah, they can find a better solution, they're philosophers after all.

### One fork all, all fork one

After putting all of their brain power together, philosophers finally come up with a solution so they can all eat spaghettis with two forks despite having only one fork per philosophers. The answer: "Why are we here, just to suffer?". Oh right,
they're philosophers, how could they find a practical useful answer to real physical problem? So they turn to you, the only rational being still left in this universe. In order to find the answer, you perform the very old and sacred ritual called
"prompt-hus to chatgpt-hus", and suddenly, everything becomes clear! First, every philosopher 
- Prevents data races
- Avoids deadlocks
- Respects strict timing constraints
- Correctly detects philosopher death and simulation termination

Each philosopher is implemented as a separate thread using POSIX threads (`pthread`), and forks are protected using mutexes.

## Instructions

### Requirements
- A Unix-based system
- GCC or Clang
- POSIX threads support
- A solid conscience knowing you are going to let
  clearly clueless philosophers die of starvation

### Compilation

To compile the project, run:

```bash
make
```
