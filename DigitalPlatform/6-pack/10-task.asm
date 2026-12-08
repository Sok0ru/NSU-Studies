	asect 	0x00
	# WRITE YOUR CODE HERE
	
	ldi r0, array
	ldi r1, 8
	ldi r2, 0

	while
		tst r1
	stays nz
		if
			ldi r0, array
			add r1, r0
			ld r0, r0
			tst r0
		is mi
			st r1, r2
			inc r1
			pop r2
		else
			push r3
			dec r2
			inc r0
		fi
	wend

	# at this point 'res' has the answer
	ldi   r0,res
	halt
inputs>
array:	dc	 5,-1,-3,7,4,2,2,-8 # choose some numbers for testing
endinputs>
res:	ds	8
	end
