asect  0x00

# =================================
# INSERT YOUR CODE BELOW
# Executable instructions only
# No dc or ds pseudo-instructions
# Do not include a halt instruction: that has been done already (below)
# ---------------------------------------------------------------------
	ldi r1, a
	ld r1, r1
	
	ldi r0, 0
	ldi r2, 1
	ldi r3, 2
	
if 
	cmp r1, r0
is eq
	ldi r2, x
	ld r2, r2
	not r2
	ldi r0, ans
fi

if 
	cmp r1, r2	
is eq
	ldi r2, x
	ld r2, r2
	ldi r3, y
	ld r3, r3
	
	add r3, r2
	ldi r0, ans
fi

if 
	cmp r1, r3
is eq
	ldi r2, z
	ld r2, r2
	ldi r3, y
	ld r3, r3
	
	sub r3, r2
	ldi r0, ans
fi
	st r0, r2

# =================================
# LEAVE THIS PART OF THE FILE ALONE
# Do not change the next two instructions: they must be the last two
# instructions executed by your program.
    ldi r0, ans  # Loads the address of your result into r0 for the robot
    halt         # Brings execution to a halt

# =================================
# DATA GOES BELOW
# We have set this up for you, but you will need to test your program by
# compiling and running it several times with different input data values
# (different bit-strings placed at addresses a, x, y and z)
# ---------------------------------------------------------------------

INPUTS>
a:    dc 2   # replace these three numbers
x:    dc 5     # by your choice of integers
y:    dc 3     #  for testing purposes
z:    dc 7
ENDINPUTS>

ans:  ds 1     # one byte reserved for the result
end

