# estaci-n-vigilia-1
#integrantes
Pavia navarro ziza carey
Magaña Ledezma samuel
Barrueta dylan
#CRN
325035208
222519026
222686267

#descripcion del proyecto 
simulacion de una estacion de tren que implimenta las tres fases solicitadas para el corte parcial
1 fase(bufer dinamico)
registrar usuarios,gestionar reportes y para pasar tarjeta
fase 2(lista enlazada)
almacenar y mostrar el historial de tarjitas
fase 3 ( pila)
el ultimo en entrar es el primero en salir,deshacer registro

##archivos del proyecto
-main.c
codigo fuerte completa con comentarios
-readme.md
documentación del proyecto
##copilacion y ejecucion
copilacion: gcc-wall-o estacion main.c
ejecutar:windows-estacion.exe 
linus/mac-./estacion 
pasos de uso
1-abrie la terminal en la carpeta donde esta el archivo maic.c
2-escribir el comando de copilacion de arriba y preciona Enter
3-si no hay errores, escribe el comando para ejecutar segun tu sistema operativo
4-elegir la opcion que quiera del menu
5-cuando termines,seleciona la opcion 0 para salir correctamente y liberar memoria 
##liberacion de memoria
al seleccionar la opcion 0 se ejecuta free() para el arreglo dinamico y se recorre la lista anlazada liberando cada nodo, evitando fugas de memoria

