// Inicio 27/05 22:50
#include "funcoes.h"

void menu_inicial()
{
    int opcao; // variavel para o switch
    do
    {
        cout << "\n========== MENU INICIAL ==========\n\n1 - Criar conta\n2 - Login\n0 - Sair\n\nOpcao escolhida: ";
        cin >> opcao;
        switch (opcao)
        {
        case 1:
            criar_conta();
            break;
        case 2:
            menu_login();
            break;
        case 0:
            cout << "### ENCERRANDO... ###";
            exit(0); // aprendi 01
        default:
            cout << "\nOpcao invalida! Digite novamente...";
            break;
        }

    } while (opcao != 0);
}

void criar_conta()
{
    Usuario usuario_cc;

    cout << "\n========== CRIAR CONTA ==========\n\n";
    cout << "Nome completo: ";
    cin.ignore();
    getline(cin, usuario_cc.nome_completo);

    cout << "Idade: ";
    cin >> usuario_cc.idade;
    if (usuario_cc.idade < 18)
    {
        cout << "Menores de 18 anos nao pode criar conta no *** INSTA TERMINAL ***";
        return; // Retorna para a funcao menu_inicial
    }
    cin.ignore();
    cout << "Username: ";
    getline(cin, usuario_cc.username);

    cout << "Senha: ";
    getline(cin, usuario_cc.senha);

    usuarios.push_back(usuario_cc); // Essa linha vai pegar todos os dados e armazenar no vetor [usuarios]
    cout << "\n***** CONTA CRIADA COM SUCESSO *****\n";
}

void menu_login()
{
    string username_digitado;
    string senha_digitada;
    bool encontrado = false; // flag q josenalde comentou
    cout << "\n========== MENU DE LOGIN ==========\n\n";

    cin.ignore();
    cout << "Username: ";
    getline(cin, username_digitado);

    cout << "Senha: ";
    getline(cin, senha_digitada);

    for (int i = 0; i < usuarios.size(); i++)
    // Vai percorrer todo o vetor pra encontrar se o user e a senha digitada bate com o que ta armazenado
    {
        if (username_digitado == usuarios[i].username && senha_digitada == usuarios[i].senha)
        {
            // Se sim o booleano que era false agora e true pq achou.
            encontrado = true;
            cout << "\n***** Login realizado com sucesso! *****\n";
            usuario_logado = usuarios[i].username; // criei essa variavel pra receber o usuario que vai logar
            menu_principal();
            return; // Esse return vai servir pra encerrar a funcao menu_login
        }
    }
    if (encontrado == false) // Se nao encontrasse, cairia nesse if que daria login invalido
    {
        cout << "\n##### Login invalido! #####\nUsername ou senha digitados incorretamente.\n";
    }
}

void menu_principal()
{
    int opcao; // novamente para o switch
    Post enviar_post;
    do
    {
        cout << "\n========== TERMINAL INSTA ==========\n\n1 - CRIAR POST\n2 - VER FEED\n3 - MEU PERFIL\n4 - LISTAR USUARIOS\n5 - LOGOUT\n\nOpcao escolhida: ";
        cin >> opcao;
        switch (opcao)
        {
        case 1:
            Criar_post();
            break;
        case 2:
            Feed();
            break;
        case 3:
            Meu_perfil();
            break;
        case 4:
            Listar_usuarios();
            break;
        case 5:
            Logout();
            break;
        default:
            cout << "\nOpcao invalida! Digite novamente...";
            break;
        }
    } while (opcao != 5);
}

void Criar_post()
{
    Post enviar_post;
    cout << "\n========== CRIAR POST ==========\n\nDigite seu post > ";

    enviar_post.autor = usuario_logado; // enviar post que e da struct post na parte do autor vai receber o usuario logado
    cin.ignore();
    getline(cin, enviar_post.texto);
    posts.push_back(enviar_post);
    //depois que criar o post vai buscar no vetor o se o user e igual com o usuario logado, se sim vai aumentar a quantidade de post dele.
    for (int i = 0; i < usuarios.size(); i++)
    {
        if (usuarios[i].username == usuario_logado)
        {
            usuarios[i].quantidade_posts++;
        }
        
    }
    cout << "\n***** Post publicado com sucesso! *****\n";
}

void Feed()
{
    int post_escolhido;
    cout << "\n========== FEED INSTA TERMINAL ==========\n\n";

    if (posts.empty()) // aprendi 02. empty é mas bonito que escrever == 0 kkkk
    {
        cout << "\nNenhum post encontrado! :(\n";
    }
    else
    {
        for (int i = 0; i < posts.size(); i++)
        {
            cout << "[ POST #" << i + 1 << " ]\n"; // i + 1 altera o numero do post a cada loop 1, 2, 3...
            cout << "Autor: " << posts[i].autor << endl;
            cout << "Curtidas: " << posts[i].curtidas << endl;
            cout << "Texto do post...[ " << posts[i].texto << " ]\n";
            cout << "--------------------------------------------------\n";
        }
        cout << "Digite o numero do post para curtir: >";
        cin >> post_escolhido;
        if (post_escolhido > 0 && post_escolhido <= posts.size())
        {
            posts[post_escolhido - 1].curtidas++; // Essa parte da curtida foi a mais trabalhosa de todas, n sei se foi pq o celebro ja n estava mais funcionando... precisei de IA, porem só ajuda, sem codigo dado...
            cout << "\n***** Voce curtiu o post! *****\n";
        }
        else
        {
            cout << "\nNumero de post invalido!\n";
        }
        // primeira pausa 28/05 04:49, cabeca já fritou...
        // retomando 28/05 19:42
    }
}

void Meu_perfil()
{
    bool encontrou = false;
    cout << "\n========== MEU PERFIL ==========\n\n";
    for (int i = 0; i < usuarios.size(); i++)
    {
        if (usuarios[i].username == usuario_logado)
        {
            encontrou = true;
            cout << "Nome: " << usuarios[i].nome_completo << endl;
            cout << "Username: " << usuarios[i].username << endl;
            cout << "Posts: " << usuarios[i].quantidade_posts << endl;
            return;
        }
    }
    if (encontrou == false)
    {
        cout << "\nUsuario nao encontrado! :(\n";
        return;
    }  
}

void Listar_usuarios()
{
    cout << "\n========== LISTA DE USUARIOS ==========\n\n";
    for (int i = 0; i < usuarios.size(); i++)
    {
        cout << i + 1 << " - " << usuarios[i].username << endl;
    }
}

void Logout()
{
    cout << "\n========== LOGOUT ==========\n\n";
    usuario_logado = "";
    cout << "\n*** Logout realizado! ***\n";
    return; 
}

string usuario_logado; // deixei essa variavel global pq preciso dela em todas as funcoes, se nao, n conseguiria saber qual usuario estava logado
vector<Usuario> usuarios;
vector<Post> posts;


