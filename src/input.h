#ifndef INPUT_H
#define INPUT_H

#define KEY_NONE   (-1)    
#define KEY_LEFT   1001    
#define KEY_RIGHT  1002    
#define KEY_ESC    27

int  input_init(void);

void input_close(void);

int  input_key(void);

#endif