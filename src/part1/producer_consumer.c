
#include <stdio.h>
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>


#include <stdlib.h>


//les éléments qui vont etre prodiuits
#define nombreobjets 131072 

//taille du buffer(inpirée dans le cours)
#define N 8// places dans le buffer
pthread_mutex_t mutex;
sem_t empty;
sem_t full;
int buffer[N];
int remplir = 0;  // prochaine case à remplir
int vider = 0; // prochaine case à vider
int nb_prod; // nb de producteurs
int nb_cons; // nb de consommateurs

//le nombre d'éléments que le thread id produit/consomme
int nombreelem(int id, int nb_threads) {
  int partie = nombreobjets / nb_threads;   
  int reste = nombreobjets % nb_threads;  
  if (id < reste) {
    return partie + 1;
  }
  return partie;
}

// inspiré du syllabus
void error(int err, char *msg) {
  fprintf(stderr,"%s a retourné %d, message d'erreur : %s\n",msg,err,strerror(errno));
  exit(EXIT_FAILURE);
}

//simule le traitement de l'élément qui est produit
int produce(int item) {
  for (int i=0; i<10000; i++); 
  return item;
}


// remove du cours adapté 
int remove_item(void) {
  int item = buffer[vider];
  vider = (vider + 1) % N;
  return item;
}



// on simule le traitement de l'élément consommé
void consume(int item) {
  (void) item; //void item sert à pas se prendre un warning pcq on utilise pas la variavble
  for (int i=0; i<10000; i++); 
}



// on insère l'élément dans le buffer et on met a jour remplir
void insert_item(int item) {
  buffer[remplir] = item;
  remplir = (remplir + 1) % N; // %N sert à retourner au début si on arrive à la fin du buffer
}

//inspiré du cours, ici c'est une signature de thread POSiX, avec une boucle bornée
void *producer(void *arg)
{
  int id = *(int *) arg;
  int item = id; 
  int n = nombreelem(id, nb_prod);
  for (int k = 0; k < n; k++)
  {
    item=produce(item);
    sem_wait(&empty);
    pthread_mutex_lock(&mutex);
     insert_item(item);
    pthread_mutex_unlock(&mutex);
    sem_post(&full);
  }
  return(NULL);
}

//inspiré du cours comme avant mais pour le consommateur
void *consumer(void *arg)
{
  int id = *(int *) arg;
  int item;
  int n = nombreelem(id, nb_cons);
  for (int k = 0; k < n; k++)
  {
    sem_wait(&full);
    pthread_mutex_lock(&mutex);
    item=remove_item();
    pthread_mutex_unlock(&mutex);
    sem_post(&empty);
    consume(item);
  }
  return(NULL);
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <nb_prod> <nb_cons>\n", argv[0]);
    return(EXIT_FAILURE);
  }
  nb_prod = atoi(argv[1]);
  nb_cons = atoi(argv[2]);
  if (nb_prod <= 0 || nb_cons <= 0) {
    fprintf(stderr, "nb_prod et nb_cons doivent être > 0\n");
    return(EXIT_FAILURE);
  }

  int err;

  // inspiré du cours
  err=pthread_mutex_init(&mutex, NULL);
  if(err!=0) error(err,"pthread_mutex_init");
  err=sem_init(&empty, 0 , N); // buffer vide
  if(err!=0) error(err,"sem_init");
  err=sem_init(&full, 0 , 0);  // buffer vide
  if(err!=0) error(err,"sem_init");

  // inspiré du cours
  pthread_t prod[nb_prod];
  pthread_t cons[nb_cons];
  int arg_prod[nb_prod];
  int arg_cons[nb_cons];

  for(int i=0;i<nb_prod;i++) {
    arg_prod[i]=i;
    err=pthread_create(&(prod[i]),NULL,&producer,(void *) &(arg_prod[i]));
    if(err!=0)
      error(err,"pthread_create");
  }
  for(int i=0;i<nb_cons;i++) {
    arg_cons[i]=i;
    err=pthread_create(&(cons[i]),NULL,&consumer,(void *) &(arg_cons[i]));
    if(err!=0)
      error(err,"pthread_create");
  }

  for(int i=0;i<nb_prod;i++) {
    err=pthread_join(prod[i],NULL);
    if(err!=0)
      error(err,"pthread_join");
  }
  for(int i=0;i<nb_cons;i++) {
    err=pthread_join(cons[i],NULL);
    if(err!=0)
      error(err,"pthread_join");
  }

  err=pthread_mutex_destroy(&mutex);
  if(err!=0) error(err,"pthread_mutex_destroy");
  err=sem_destroy(&empty);
  if(err!=0) error(err,"sem_destroy");
  err=sem_destroy(&full);
  if(err!=0) error(err,"sem_destroy");

  return(EXIT_SUCCESS);
}