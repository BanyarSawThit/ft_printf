This project has been created as part of the 42 curriculum by bsaw.

# Description
* This is the replica of the printf function from libc.
* The current implementation does not handle the buffer management of the original printf.
* This handles **cspdiuxX%**.
* All of the conversion are tested against the original printf.

# Instruction
Run `` make`` to create a libftprintf.a file.
Then can test with main.c as below:
```
cc -Wall -Werror -Wextra libftprintf.a main.c
```

# Resources
1. Man **printf** page
2. AI tools such as gemini and claude were used to create example tests for each conversion. They were sometimes used to debug but not for asking the answer directly. 