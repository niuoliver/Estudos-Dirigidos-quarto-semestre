#include <cstdio>
#include <iostream>
#include <regex>
#include <string>

using namespace std;

/*
definir um padrão regex: std::regex padrao("(padrão desejado.)");
definit uma string para análise: std::string var = "texto da string.";
iteração sobre todas as correspondências:
auto variavel_inicio = std::sregex_iterator(var.begin(), var.end(), padrao);
auto variavel_fim = std::sregex_iterator();
*/

void validaEmail()
{ // confere se endereço de email é válido.
    regex padrao_email("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9._%+-]+[a-zA-Z]{2,}$");
    string email;
    printf("Digite seu email: ");
    cin >> email;

    if (regex_match(email, padrao_email))
    {
        printf("\nEmail válido.\n");
    }
    else
    {
        printf("\nEmail inválido.\n");
    }
}

void numTel()
{ // encontra números de telefone em um texto.
    regex padrao_fone("\\(\\d{2}\\) \\d{4}-\\d{4}");
    string fones = "Lista telefônica: (13) 9754-5374 , (41) 95632-9826.";

    auto fones_inicio = sregex_iterator(fones.begin(), fones.end(), padrao_fone);
    auto fones_fim = sregex_iterator();

    printf("Números de telefones encontrados: \n");
    for (sregex_iterator i = fones_inicio; i != fones_fim; ++i)
    {
        smatch match = *i;
        cout << match.str() << endl;
    }
}

void CEP()
{ // valida o CEP.
    regex padrao_cep("\\d{5}-\\d{3}");
    string cep;
    printf("Digite seu cep:");
    cin >> cep;

    if (regex_match(cep, padrao_cep))
    {
        printf("CEP é válido.\n");
    }
    else
    {
        printf("CEP inválido.\n");
    }
}

void URL()
{ // extrair urls de um texto.
    regex padrao_url("http[s]?://[a-zA-Z0-9./_-]+");
    string texto = "confere https://site.com e http://exemplo.com.";

    auto urls_inicio = sregex_iterator(texto.begin(), texto.end(), padrao_url);
    auto urls_fim = sregex_iterator();

    printf("URLs encontradas:\n");
    for (sregex_iterator i = urls_inicio; i != urls_fim; ++i)
    {
        smatch match = *i;
        cout << match.str() << endl;
    }
}

void validSenha()
{ // valida senha de no minimo 8 caracteres, sendo ao menos 1 letra e 1 número.
    regex padrao_senha("^(?=.*[A-Za-z])(?=.*\\d)[A-Za-z\\d]{8,}$");
    string senha;
    printf("Digite sua senha: ");
    cin >> senha;

    if (regex_match(senha, padrao_senha))
    {
        printf("Senha válida.\n");
    }
    else
    {
        printf("Senha inválida.\n");
    }
}

void data()
{ // encontra datas em um texto.
    regex padrao_data(R"(\b\d{2}/\d{2}/\d{4}\b)");
    string texto = "Hoje é 24/09/2025 e ontem foi 23/09/2025.";
    auto data_incio = sregex_iterator(texto.begin(), texto.end(), padrao_data);
    auto data_fim = sregex_iterator();
    printf("Datas encontradas:");
    for (sregex_iterator i = data_incio; i != data_fim; ++i)
    {
        smatch match = *i;
        cout << match.str() << endl;
    }
}

void hora()
{ // valida o formato de horas.
    regex padrao_hora(R"(^([01]\d|2[0-3]):[0-5]\d$)");
    string hora1 = "23:45";
    string hora2 = "25:61";
    string hora3;
    printf("Que horas são agora?\n");
    cin >> hora3;
    cout << "Hora " << hora1 << " é válida? "
         << (regex_match(hora1, padrao_hora) ? "Sim" : "Não") << endl;
    cout << "Hora " << hora2 << " é válida? "
         << (regex_match(hora2, padrao_hora) ? "Sim" : "Não") << endl;
    cout << "Hora " << hora3 << "é válida?"
         << (regex_match(hora3, padrao_hora) ? "Sim" : "Não") << endl;
    cout << endl;
}

void endIp()
{ // valida endereços de ip
    regex padrao_ip(R"(^((25[0-5]|2[0-4]\d|[01]?\d\d?)\.){3}(25[0-5]|2[0-4]\d|[01]?\d\d?)$)");
    string ip1 = "192.168.0.1";
    string ip2 = "999.10.20.30";
    cout << "IP " << ip1 << " é válido? "
         << (regex_match(ip1, padrao_ip) ? "Sim" : "Não") << endl;
    cout << "IP " << ip2 << " é válido? "
         << (regex_match(ip2, padrao_ip) ? "Sim" : "Não") << endl;
    cout << endl;
}

void espacos()
{ // localiza espaços múltiplos em um texto e os converte para espaços únicos.
    regex espacos(R"(\s+)");
    string frase = "Esta    frase  tem   varios     espacos.";
    string resultado = regex_replace(frase, espacos, " ");
    cout << "Frase original: " << frase << endl;
    cout << "Frase corrigida: " << resultado << endl;
    cout << endl;
}

void html()
{ // extrai tags de html de um texto.
    regex padrao_tag(R"(<[^>]+>)");
    string html = "<html><body><h1>Titulo</h1><p>Paragrafo</p></body></html>";
    auto html_inicio = sregex_iterator(html.begin(), html.end(), padrao_tag);
    auto html_fim = sregex_iterator();

    printf("Tags HTML encontradas:\n");
    for (sregex_iterator i = html_inicio; i != html_fim; ++i)
    {
        smatch match = *i;
        cout << match.str() << endl;
    }
}
/*entradas sugeridas:
1- neumannoliver12@gmail.com
3- 82630-280
5- Diogenes3
7- horário atual no formato hh/mm*/

int main()
{
    int op;
    while (1)
    {
        printf("Escolha uma das opções.\n[1].validar E-Mail.\n[2].encontrar números de telefone.\n[3].validar CEP.\n[4].extrair URLs.\n[5].validar padrão de senha.\n[6].conferir formato de data.\n[7].verificar formato de hora.\n[8].validar endereco de IP.\n[9].substituir espacos multiplos por um único.\n[10].extrir tags de html.\n[0].encerrar.\n");
        scanf("%d", &op);

        switch (op)
        {
        case 0:
            return 0;
        case 1:
            validaEmail();
            break;
        case 2:
            numTel();
            break;
        case 3:
            CEP();
            break;
        case 4:
            URL();
            break;
        case 5:
            validSenha();
            break;
        case 6:
            data();
            break;
        case 7:
            hora();
            break;
        case 8:
            endIp();
            break;
        case 9:
            espacos();
            break;
        case 10:
            html();
            break;
        default:
            printf("Opção inválida.\n");
            break;
        }
    }
    return 0;
}