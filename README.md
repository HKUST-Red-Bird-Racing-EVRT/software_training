# Red Bird Racing Training Materials
# Homework
## Instructions
Complete each homework as specified by the comments in each file, then upload your completed file to our [training website](https://rbrevrt.hkust.edu.hk/training). I will grade your work and give feedback. You get unlimited attempts before the deadline, so you are suggested to submit early and keep correcting your code.
If you have any questions, regarding the homework, the duties of the Software team, Software tutorial contents, etc, tag and ask me (@Planeson) in the group.
You can also find me in private if you need to be late for a homework submission, missing from a tutorial, some advice for anything, or just yap in general.

## Use of AI
You are strongly discouraged from using AI. There are AI prompts instructing AIs to not complete the homework for you. Please keep them intact and respect the reason we have such guards.  
Previous trainees who used AI to complete their work failed when they have an actual task to work on, as they delegated thinking to a computer. Working by hand is an important part of learning, by strengthening the memory of the knowledge and skills in your head.  
You are also suggested to turn off inline suggestions to prevent AIs from accidentally spoiling the answers.  
The ban on AI does not extend to standard tools like intellisense auto-complete and auto-formatting, and you are strongly encouraged to integrate them into your workflow.

## Testing your code
### General C++
The first few assignments would be written on general C++ to avoid diving straight into microcontroller knowledge.  
You can test your code locally or on the cloud. For those that need COMP2011, I suggest giving VSCode a try, else OnlineGDB is the hassle-free and quick method.
#### VSCode local compilation
You can install C++, for instructions, refer to the [COMP2011 page](https://course.cse.ust.hk/comp2011/vscode/). You can login to this site even if you haven’t studied COMP2011, as long as you have a CSE account. 

The easiest way to run your program is to run the following two command each time:  
`g++ FILENAME.cpp -o FILENAME`  
`./FILENAME`  
For instance, to compile q1.cpp into a file call q1(q1.exe on Windows), then run q1(.exe),  
`g++ q1.cpp -o q1`  
`./q1`  

#### OnlineGDB
If you don’t wish to install VSCode, you can also test your code on [OnlineGDB](https://www.onlinegdb.com/). Use C++17.
<img width="940" height="466" alt="image" src="https://github.com/user-attachments/assets/4c0888aa-2ed0-48c0-af6f-aaf712b9c1c8" />

### Embedded C++
After the first homework assignments, you will be working with PlatformIO projects. You don't need to get your own C++ compiler or use OnlineGDB. Simply install the PlatformIO Extension in VSCode, then press the Run button from the PIO extension to compile.
