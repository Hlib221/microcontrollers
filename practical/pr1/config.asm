        LIST P=16F84A
        #include <P16F84A.INC>

        __CONFIG H'3FF5'

        ORG H'0000'
        GOTO START

START
        BSF STATUS, RP0

        CLRF TRISA
        CLRF TRISB

        BCF STATUS, RP0

        CLRF PORTA
        CLRF PORTB

LOOP
        CLRWDT

        MOVLW B'01010101'
        MOVWF PORTB

        GOTO LOOP

        END
