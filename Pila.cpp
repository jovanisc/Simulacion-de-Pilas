#include <iostream>
#include <fstream>
#include <conio.h>
#include <windows.h>

using namespace std;


class Posicion{
      
      public:
             void posicionar(int x, int y){
                            COORD coordenadas;
                            coordenadas.X = (x - 1);
                            coordenadas.Y = (y - 1);  
                            SetConsoleCursorPosition (GetStdHandle(STD_OUTPUT_HANDLE), coordenadas);     
             }
                  
};


class BarraAnimada : public Posicion{
      
      private:
              int x, y, largo;
      
      public:
             
             BarraAnimada(int posX, int posY, int largoX) : x(posX), y(posY), largo(largoX){}
             
             void hacer_barra(){
                  posicionar(x, y); cout << "\xDA"; // esquina superior izquierda
                  posicionar(x, (y + 3)); cout << "\xC0"; // esquina inferior izquierda
                  for(int i = (x + 1); i <= ((x + largo) - 1); i++){
                          posicionar(i, y); cout << "\xC4"; // lineas horizontales superiores
                          posicionar(i, (y + 3)); cout << "\xC4"; // lineas horizontales inferiores
                  }
                  for(int j = (y + 1); j <= (y + 2); j++){
                          posicionar(x, j); cout << "\xB3"; // lineas verticales izquierdas
                          posicionar((x + largo), j); cout << "\xB3"; // lineas verticales derecha                      
                  }
                  posicionar((x + largo), y); cout << "\xBF"; // lineas horizontales superiores
                  posicionar((x + largo), (y + 3)); cout << "\xD9"; // esquina inferior izquierda 
                  for(int i = (x + 1); i < (x + largo); i++){   
                          Sleep(100);              
                          posicionar(i, (y + 1)); cout << "\xDB"; // esquina superior derecha                  
                          posicionar(i, (y + 2)); cout << "\xDB"; // esquina inferior derecha
                  }
             }
                         
};


class CuadroGraficoVertical : public Posicion{
      
      private:
              int cantidad, anchoX, largoY, x, y;
      
      public:
             CuadroGraficoVertical(int cant, int altoX, int altoY, int posX, int posY) : cantidad(cant), anchoX(altoX), largoY(altoY), x(posX), y(posY){}
             
             void dibujar(){
                  dibujar_vertical();     
             }
             
             int obtener_cantidad(){
                 return cantidad;    
             }
             
             int obtener_altoX(){
                 return anchoX;    
             }
             
             int obtener_altoY(){
                 return largoY;    
             }
             
             int obtener_posX(){
                 return x;    
             }
             
             int obtener_posY(){
                 return y;    
             }
             
      private:
             void dibujar_vertical(){
                  posicionar(x, y); cout << "\xC9"; // esquina superior izquierda
                  posicionar((anchoX + x), y); cout << "\xBB"; // equina superior derecha
                  for(int i = 1; i <= (cantidad + 1); i++){
                          if(i <= cantidad){
                              for(int j = 1; j <= (largoY - 1); j++){
                                      posicionar(x, (((y + (largoY * i)) - largoY) + j)); cout << "\xBA"; //lineas verticales izquierda
                                      posicionar((x + anchoX), (((y + (largoY * i)) - largoY) + j)); cout << "\xBA"; //lineas verticales derecha                                  
                              }
                          }
                          if(i < cantidad){
                               posicionar(x, (y + (largoY * i))); cout << "\xCC"; // empalmes izquierdos    
                               posicionar((x + anchoX), (y + (largoY * i))); cout << "\xB9"; // empalmes izquierdos                               
                          }
                          for(int k = 1; k <= (anchoX - 1); k++){
                                  posicionar((x + k), (y + ((largoY * i) - largoY))); cout << "\xCD"; // lineas horizontales
                          }
                  }
                  posicionar(x, (y + (largoY * cantidad))); cout << "\xC8"; // esquina inferior izquierda
                  posicionar((anchoX + x), (y + (largoY * cantidad))); cout << "\xBC"; // equina inferior derecha                  
             }      
             
}; 


class Pila{
      
      private:
              int *pila;
              const int MAX;
              int tope;
              
      public:
             Pila(int tamano) : MAX(tamano), tope(-1){
                      pila = new int[tamano];
             }
             
             int obtener_tamano(){
                  return MAX;     
             }
             
             int obtener_tope(){
                  return (tope + 1);     
             }
             
             bool pila_vacia(){
                  return (tope == -1) ? true: false;     
             }
             
             bool pila_llena(){
                  return (tope == (MAX - 1)) ? true: false;     
             }
             
             void meter(int elemento){
                  if(pila_llena() == false){
                                  tope++;
                                  pila[tope] = elemento;                
                  }     
             }
             
             int sacar(){
                 int tem = 0;
                 if(pila_vacia() == false){
                                 tem = pila[tope];
                                 tope--;                
                 }
                 return tem;    
             }
                                
};


class PilaGrafica : public Pila, public Posicion{
      
      private:
              CuadroGraficoVertical cuadro;
              int *pila;
              
      public:
             PilaGrafica(int tamano, int cantDigitos, int altoCuadros, int x, int y) : Pila(tamano), cuadro(CuadroGraficoVertical(tamano, (cantDigitos + 3), (altoCuadros + 1), x, y)){
                             pila = new int[tamano];
                             hacer_pila();                        
             }
             
      private:
              void hacer_pila(){
                   system("color 0a");
                   cuadro.dibujar();
                   for(int i = ((cuadro.obtener_posY() + (cuadro.obtener_cantidad() * cuadro.obtener_altoY())) - (cuadro.obtener_altoY() / 2)), j = 1; j <= cuadro.obtener_cantidad(); j++, i -= cuadro.obtener_altoY()){
                           posicionar((cuadro.obtener_posX() - 2), i); cout << j;                
                   }           
              }
              
              void actualizar(){
                   for(int i = 1, j = ((cuadro.obtener_posY() + (cuadro.obtener_cantidad() * cuadro.obtener_altoY())) - (cuadro.obtener_altoY() / 2)); i <= obtener_tope(); i++, j -= cuadro.obtener_altoY()){
                           posicionar((cuadro.obtener_posX() + 2), j); cout << pila[i - 1];        
                   }
                   for(int i = 1, j = ((cuadro.obtener_posY() + (cuadro.obtener_cantidad() * cuadro.obtener_altoY())) - (cuadro.obtener_altoY() / 2)); i <= cuadro.obtener_cantidad(); i++, j -= cuadro.obtener_altoY()){
                           posicionar(((cuadro.obtener_posX() + cuadro.obtener_altoX()) + 2), j); cout << "        ";        
                   }                   
                   if(pila_vacia() == false){
                                   posicionar(((cuadro.obtener_posX() + cuadro.obtener_altoX()) + 2), ((((cuadro.obtener_posY() + (cuadro.obtener_cantidad() * cuadro.obtener_altoY())) - (cuadro.obtener_altoY() / 2))) - (cuadro.obtener_altoY() * (obtener_tope() - 1)))); cout << "<\xC4\xC4 cima";     
                   }else
                        posicionar(0, 0);
              }
              
              void animacion_entrada(int elemento){
                   int x = (cuadro.obtener_posX() + 2);
                   int y = ((((cuadro.obtener_posY() + (cuadro.obtener_cantidad() * cuadro.obtener_altoY())) - (cuadro.obtener_altoY() / 2))) - (cuadro.obtener_altoY() * (obtener_tope() - 1)));           
                   for(int i = 1; i <= 3; i++){
                           Sleep(350); 
                           posicionar(x, y); cout << elemento; 
                           Sleep(350);
                           posicionar(x, y); 
                           for(int j = x; j <= ((cuadro.obtener_posX() + cuadro.obtener_altoX()) - 2); j++){
                                   cout << " ";                                           
                           }                                                            
                   }                    
              }
              
      public:
             void g_meter(int elemento){
                  if(pila_llena() == false){
                      pila[obtener_tope()] = elemento;
                      meter(elemento); 
                      animacion_entrada(elemento);
                      actualizar();
                  }else{
                        system("color 0c");
                        for(int i = 1; i <= 3; i++){
                                Sleep(200);
                                posicionar(cuadro.obtener_posX(), (cuadro.obtener_posY() - 1)); cout << "pila llena";        
                                Sleep(200);
                                posicionar(cuadro.obtener_posX(), (cuadro.obtener_posY() - 1)); cout << "          ";                                
                        }
                        posicionar(cuadro.obtener_posX(), (cuadro.obtener_posY() - 1)); cout << "pila llena";
                        Sleep(2000);
                        posicionar(cuadro.obtener_posX(), (cuadro.obtener_posY() - 1)); cout << "          ";
                        system("color 0a");      
                  }                  
             }
             
             void g_sacar(){
                  if(pila_vacia() == false){                  
                      int tem = pila[obtener_tope() - 1];                  
                      animacion_entrada(tem);
                      sacar();
                      actualizar();
                  }else{
                        system("color 0c");
                        for(int i = 1; i <= 3; i++){
                                Sleep(200);
                                posicionar(cuadro.obtener_posX(), ((cuadro.obtener_posY() + (cuadro.obtener_altoY() * cuadro.obtener_cantidad())) + 1)); cout << "pila vacia";        
                                Sleep(200);
                                posicionar(cuadro.obtener_posX(), ((cuadro.obtener_posY() + (cuadro.obtener_altoY() * cuadro.obtener_cantidad())) + 1)); cout << "          ";                                
                        }
                        posicionar(cuadro.obtener_posX(), ((cuadro.obtener_posY() + (cuadro.obtener_altoY() * cuadro.obtener_cantidad())) + 1)); cout << "pila vacia";
                        Sleep(2000);
                        posicionar(cuadro.obtener_posX(), ((cuadro.obtener_posY() + (cuadro.obtener_altoY() * cuadro.obtener_cantidad())) + 1)); cout << "          ";
                        system("color 0a");                               
                  }     
             }
             
             void re_dibujar(){
                  hacer_pila();
                  actualizar();     
             }
                                                            
};


class MenuPilaGrafica : public Posicion{
      
      private:
              PilaGrafica pila;
              BarraAnimada barra;
              
      public:
             MenuPilaGrafica(int tamano) : pila(PilaGrafica(tamano, 4, 3, 4, 4)), barra(BarraAnimada(12, 18, 55)){
                                 re_dibujar();                    
             }
             
             void re_dibujar(){
                  system("cls");
                  ifstream lector;
                  string linea;
                  lector.open("presentacion.scc");
                  if(lector.is_open()){
                                       int i = 5;
                                       while(!lector.eof()){
                                                            getline(lector, linea);
                                                            posicionar(12, i); cout << linea << endl;
                                                            i++;             
                                       }                                          
                  }
                  barra.hacer_barra();
                  system("cls"); 
                  pila.re_dibujar();                                   
                  iniciar();     
             }
             
      private:
             void iniciar(){                  
                  int opcion;                  
                  do{                    
                      posicionar(44, 2); cout << "Simulacion de una Pila";
                      posicionar(46, 6); cout << "Seleccione Opcion";
                      posicionar(45, 8); cout << "1- Agregar elemento"; 
                      posicionar(45, 9); cout << "2- Quitar elemento";
                      posicionar(45, 10); cout << "0- Salir";                                    
                      for(int i = 40; i < 70; i++){
                            posicionar(i, 4); cout << "\xB2";
                            posicionar(i, 12); cout << "\xB2";                       
                      }
                      for(int i = 4; i <= 12; i++){
                            posicionar(40, i); cout << "\xB2";
                            posicionar(70, i); cout << "\xB2";                                     
                      } 
                      posicionar(66, 10); cin >> opcion;
                      posicionar(66, 10); cout << "    ";
                      switch(opcion){
                                     case 1:
                                          if(pila.pila_llena() == false){
                                                          int elemento;
                                                          posicionar(41, 14); cout << "Ingrese un numero entero: ";
                                                          posicionar(67, 14); cin >> elemento;
                                                          pila.g_meter(elemento);
                                          }else{
                                              pila.g_meter(0);
                                          }   
                                          break;      
                                     case 2:
                                          pila.g_sacar();  
                                          break;   
                                     case 0:
                                          continue;     
                                     default:
                                             system("color 0c");
                                             posicionar(41, 14); cout << "Error: Valor fuera del rango";
                                             posicionar(52, 15); cout << "Vuelba a intentar";
                                             getch();
                                             system("color 0a");
                                             break;                                 
                      }
                      posicionar(41, 14);
                      for(int i = 1; i <= 38; i++){ 
                              cout << " ";          
                      }
                      posicionar(52, 15); cout << "                 ";
                  }while(opcion != 0);                       
             }
                   
};


int main(){
    MenuPilaGrafica pila = MenuPilaGrafica(3);
    return 0;    
}
