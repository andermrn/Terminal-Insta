#ifndef FUNCOES_H
#define FUNCOES_H

#include <iostream>
#include <cstdlib>
#include <vector>
#include <string>

using namespace std;

void menu_inicial();
void criar_conta();
void menu_login();
void menu_principal();
void Criar_post();
void Feed();
void Listar_usuarios();
void Meu_perfil();
void Logout();

struct Usuario
{
    string nome_completo;
    string username;
    string senha;
    int idade;
    int quantidade_posts = 0;
};

struct Post
{
    string autor;
    string texto;
    int curtidas = 0;
};

extern string usuario_logado;
extern vector<Usuario> usuarios;
extern vector<Post> posts;

#endif