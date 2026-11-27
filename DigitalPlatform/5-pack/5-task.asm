asect  0x00

# =================================
# INSERT YOUR CODE BELOW
# Executable instructions only
# No dc or ds pseudo-instructions
# Do not include a halt instruction: that has been done already (below)
# ---------------------------------------------------------------------
ldi r1, x
ld r1, r1

ldi r2, y
ld r2, r2

ldi r3, 5

add r1, r3

if 
cmp r3, r2
is eq
ldi r0, ans

move r1, r2
add r1, r2
add r1, r2
st r0, r2
fi

if 
cmp r2, r3
is mi
ldi r0, ans

move r1, r2
add r1, r2
add r1, r2
st r0, r2

else 
ldi r0, ans
ldi r1, z
ld r1, r1
ldi r2, y
ld r2, r2

ldi r3, 7
add r3, r1
add r2, r2
sub r1, r2
st r0, r2
fi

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
# (different bit-strings placed at addresses x, y and z)
# ---------------------------------------------------------------------

INPUT>
x:    dc 1    # replace these three numbers
y:    dc 6     # by your choice of integers
z:    dc 5     #  for testing purposes
ENDINPUTS>

ans:  ds 1     # one byte reserved for the result
end

