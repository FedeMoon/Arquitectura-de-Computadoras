#incicializacion de registros
add $2, $0, $0	# primera posicion
li $1, 1	# $1 = 1 segunda posicion
li $3, 10	#condicion de paro (cambar 5 por n numero)
li $4, 1	#decremento

#bucle principal
add $5, $0, $0	# $5 = 0 + 0 variable a aumentar (resultado)
next:
beq $3, $0, out	# Si $3 == 0 salta a 'out'
sub  $3, $3, $4	# $3 = $3 - 1
add $5, $2, $1	#Suma los valores
add $2, $1, $0 	#Cambio de las posiciones n - 2
add $1, $5, $0	#Cambio de la posicion n - 1
beq $0, $0, next 	#salto incondicional 'next'
out: