#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// ---------- Prototipos ----------

void excluirTarefas(vector<string>& tarefas,
                    vector<string>& descricao,
                    vector<string>& prioridade,
                    vector<string>& status);

void Prioridade(vector<string>& tarefas,
                vector<string>& descricao,
                vector<string>& prioridade,
                vector<string>& status);

void estatisticas(vector<string>& tarefas,
                  vector<string>& prioridade,
                  vector<string>& status);

void removerTarefas(vector<string>& tarefas,
                    vector<string>& descricao,
                    vector<string>& prioridade,
                    vector<string>& status);

void reabrirTarefas(vector<string>& tarefas,
                    vector<string>& descricao,
                    vector<string>& prioridade,
                    vector<string>& status);

void concluirTarefas(vector<string>& tarefas,
                     vector<string>& status,
                     vector<string>& prioridade,
                     vector<string>& descricao);

void salvarTarefas(vector<string>& tarefas,
                   vector<string>& descricao,
                   vector<string>& prioridade,
                   vector<string>& status);

void carregarTarefas(vector<string>& tarefas,
                     vector<string>& descricao,
                     vector<string>& prioridade,
                     vector<string>& status);

void editor(vector<string>& tarefas,
            vector<string>& descricao,
            vector<string>& prioridade,
            vector<string>& status);

void Pesquisa(vector<string> tarefas,
              vector<string>& descricao,
              vector<string>& prioridade,
              vector<string>& status);

string Prioridade(string prioridade2);
string descricaoTarefa(string descricao1);
string nomeTarefa(string tarefas1);


// ---------- Programa principal ----------

int main() {

    vector<string> tarefas;
    vector<string> descricao;
    vector<string> prioridade;
    vector<string> status;

    string tarefas1, descricao1, prioridade1, status1;
    int opc;
    char pc = 's', c = 's';

    carregarTarefas(tarefas, descricao, prioridade, status);

    while (pc == 's' || pc == 'S') {

        cout << "\n========== TASKFLOW ==========\n\n";

        cout << "1 - Adicionar tarefa\n";
        cout << "2 - Listar tarefas\n";
        cout << "3 - Pesquisar tarefa\n";
        cout << "4 - Editar tarefa\n";
        cout << "5 - Concluir tarefa\n";
        cout << "6 - Reabrir tarefa\n";
        cout << "7 - Remover tarefa\n";
        cout << "8 - Estatisticas\n";
        cout << "9 - Filtrar por prioridade\n";
        cout << "10 - Apagar todas as tarefas\n";
        cout << "0 - Sair\n";

        cout << "\nEscolha uma opcao: ";
        cin >> opc;

        while (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Escreva apenas numeros: ";
            cin >> opc;
        }

        cin.ignore(1000, '\n');

        switch (opc) {

            case 1: {

                while (c == 's' || c == 'S') {

                    tarefas1 = nomeTarefa(tarefas1);
                    tarefas.push_back(tarefas1);

                    descricao1 = descricaoTarefa(descricao1);
                    descricao.push_back(descricao1);

                    prioridade1 = Prioridade(prioridade1);
                    prioridade.push_back(prioridade1);

                    status1 = "pendente";
                    status.push_back(status1);

                    salvarTarefas(tarefas, descricao, prioridade, status);

                    cout << "\nDeseja adicionar mais alguma tarefa? [s/n]: ";
                    cin >> c;
                    cin.ignore(1000, '\n');
                }

                c = 's';
                break;
            }

            case 2: {

                if (tarefas.empty()) {
                    cout << "\nVoce nao possui nenhuma tarefa!\n";
                } else {

                    cout << "\n========== SUAS TAREFAS ==========\n";

                    for (int i = 0; i < tarefas.size(); i++) {

                        cout << "\nTarefa " << i + 1 << ":\n";
                        cout << "Nome: " << tarefas[i] << endl;
                        cout << "Descricao: " << descricao[i] << endl;
                        cout << "Prioridade: " << prioridade[i] << endl;
                        cout << "Status: " << status[i] << endl;
                        cout << "---------------------------------\n";
                    }
                }

                break;
            }

            case 3: {
                Pesquisa(tarefas, descricao, prioridade, status);
                break;
            }

            case 4: {
                editor(tarefas, descricao, prioridade, status);
                break;
            }

            case 5: {
                concluirTarefas(tarefas,status,prioridade,descricao);
                break;
            }

            case 6: {
                reabrirTarefas(tarefas, descricao, prioridade, status);
                break;
            }

            case 7: {
                removerTarefas(tarefas, descricao, prioridade, status);
                break;
            }

            case 8: {
                estatisticas(tarefas, prioridade, status);
                break;
            }

            case 9: {
                Prioridade(tarefas, descricao, prioridade, status);
                break;
            }

            case 10: {
                excluirTarefas(tarefas, descricao, prioridade, status);
                break;
            }

            case 0: {
                cout << "\nEncerrando TaskFlow...\n";
                return 0;
            }

            default: {
                cout << "\nOpcao invalida!\n";
                break;
            }
        }

        cout << "\nDeseja fazer mais alguma coisa? [s/n]: ";
        cin >> pc;
        cin.ignore(1000, '\n');
    }

    cout << "\nTaskFlow encerrado. Ate mais!\n";

    return 0;
}
// ---------- Cadastro de tarefas ----------

string nomeTarefa(string tarefas1) {

    cout << "\nQual sua tarefa?\n";
    getline(cin, tarefas1);

    while (tarefas1.find_first_not_of(" ") == string::npos) {

        cout << "Nao aceitamos espacos em branco.\n";
        cout << "Digite novamente: ";

        getline(cin, tarefas1);
    }

    return tarefas1;
}


string descricaoTarefa(string descricao1) {

    cout << "\nDescreva a tarefa:\n";
    getline(cin, descricao1);

    while (descricao1.find_first_not_of(" ") == string::npos) {

        cout << "Nao aceitamos espacos em branco.\n";
        cout << "Tente novamente: ";

        getline(cin, descricao1);
    }

    return descricao1;
}


string Prioridade(string prioridade2) {

    int prioridade1;

    cout << "\nQual a prioridade da tarefa?\n";
    cout << "1 - Baixa\n";
    cout << "2 - Media\n";
    cout << "3 - Alta\n";

    cout << "Escolha: ";
    cin >> prioridade1;

    while (cin.fail() || prioridade1 < 1 || prioridade1 > 3) {

        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Opcao invalida. Escolha novamente: ";
        cin >> prioridade1;
    }

    switch (prioridade1) {

        case 1:
            prioridade2 = "baixa";
            break;

        case 2:
            prioridade2 = "media";
            break;

        case 3:
            prioridade2 = "alta";
            break;
    }

    cin.ignore(1000, '\n');

    return prioridade2;
}


// ---------- Pesquisar tarefa ----------

void Pesquisa(vector<string> tarefas,
              vector<string>& descricao,
              vector<string>& prioridade,
              vector<string>& status) {

    string pesquisa1;
    bool encontrado = false;

    if (tarefas.empty()) {
        cout << "\nNenhuma tarefa cadastrada!\n";
        return;
    }

    cout << "\nQual tarefa deseja encontrar?\n";
    getline(cin, pesquisa1);

    while (pesquisa1.find_first_not_of(" ") == string::npos) {
        cout << "Nao aceitamos espacos em branco.\n";
        cout << "Escreva novamente: ";
        getline(cin, pesquisa1);
    }

    for (int i = 0; i < tarefas.size(); i++) {

        if (tarefas[i].find(pesquisa1) != string::npos) {

            encontrado = true;

            cout << "\nTarefa encontrada:\n";
            cout << "Nome: " << tarefas[i] << endl;
            cout << "Descricao: " << descricao[i] << endl;
            cout << "Prioridade: " << prioridade[i] << endl;
            cout << "Status: " << status[i] << endl;
        }
    }

    if (!encontrado) {
        cout << "\nTarefa nao encontrada.\n";
    }
}
// ---------- Editar tarefa ----------

void editor(vector<string>& tarefas,
            vector<string>& descricao,
            vector<string>& prioridade,
            vector<string>& status) {

    string tarefa;
    int escolha;
    bool encontrado = false;

    if (tarefas.empty()) {
        cout << "\nNenhuma tarefa cadastrada!\n";
        return;
    }

    cout << "\nQual tarefa deseja editar?\n";
    getline(cin, tarefa);

    while (tarefa.find_first_not_of(" ") == string::npos) {
        cout << "Nao aceitamos espacos em branco.\n";
        cout << "Escreva novamente: ";
        getline(cin, tarefa);
    }

    for (int i = 0; i < tarefas.size(); i++) {

        if (tarefas[i].find(tarefa) != string::npos) {

            encontrado = true;

            cout << "\nTarefa encontrada: " << tarefas[i] << endl;

            cout << "\nO que deseja alterar?\n";
            cout << "1 - Descricao\n";
            cout << "2 - Nome da tarefa\n";
            cout << "3 - Prioridade\n";

            cout << "Escolha: ";
            cin >> escolha;

            while (cin.fail() || escolha < 1 || escolha > 3) {

                cin.clear();
                cin.ignore(1000, '\n');

                cout << "Opcao invalida. Escolha novamente: ";
                cin >> escolha;
            }

            cin.ignore(1000, '\n');

            switch (escolha) {

                case 1: {

                    cout << "\nDigite a nova descricao:\n";
                    getline(cin, descricao[i]);

                    while (descricao[i].find_first_not_of(" ") == string::npos) {
                        cout << "A descricao nao pode ficar vazia: ";
                        getline(cin, descricao[i]);
                    }

                    cout << "\nDescricao alterada com sucesso!\n";
                    break;
                }

                case 2: {

                    cout << "\nDigite o novo nome:\n";
                    getline(cin, tarefas[i]);

                    while (tarefas[i].find_first_not_of(" ") == string::npos) {
                        cout << "O nome nao pode ficar vazio: ";
                        getline(cin, tarefas[i]);
                    }

                    cout << "\nNome alterado com sucesso!\n";
                    break;
                }

                case 3: {

                    int novaPrioridade;

                    cout << "\nDigite a nova prioridade:\n";
                    cout << "1 - Baixa\n";
                    cout << "2 - Media\n";
                    cout << "3 - Alta\n";

                    cout << "Escolha: ";
                    cin >> novaPrioridade;

                    while (cin.fail() || novaPrioridade < 1 || novaPrioridade > 3) {

                        cin.clear();
                        cin.ignore(1000, '\n');

                        cout << "Prioridade invalida. Escolha novamente: ";
                        cin >> novaPrioridade;
                    }

                    switch (novaPrioridade) {

                        case 1:
                            prioridade[i] = "baixa";
                            break;

                        case 2:
                            prioridade[i] = "media";
                            break;

                        case 3:
                            prioridade[i] = "alta";
                            break;
                    }

                    cin.ignore(1000, '\n');

                    cout << "\nPrioridade alterada com sucesso!\n";
                    break;
                }
            }

            salvarTarefas(tarefas, descricao, prioridade, status);

            break;
        }
    }

    if (!encontrado) {
        cout << "\nTarefa nao encontrada.\n";
    }
}


// ---------- Salvar tarefas ----------

void salvarTarefas(vector<string>& tarefas,
                   vector<string>& descricao,
                   vector<string>& prioridade,
                   vector<string>& status) {

    fstream arquivo;

    arquivo.open("tarefas.txt", ios::out);

    if (arquivo.is_open()) {

        for (int i = 0; i < tarefas.size(); i++) {

            arquivo << tarefas[i] << endl;
            arquivo << descricao[i] << endl;
            arquivo << prioridade[i] << endl;
            arquivo << status[i] << endl;
        }

        arquivo.close();

    } else {
        cout << "\nNao foi possivel abrir o arquivo.\n";
    }
}


// ---------- Carregar tarefas ----------

void carregarTarefas(vector<string>& tarefas,
                     vector<string>& descricao,
                     vector<string>& prioridade,
                     vector<string>& status) {

    fstream arquivo;

    arquivo.open("tarefas.txt", ios::in);

    if (!arquivo.is_open()) {
        return;
    }

    string tarefas1, descricao1, prioridade1, status1;

    while (getline(arquivo, tarefas1)) {

        if (!getline(arquivo, descricao1)) break;
        if (!getline(arquivo, prioridade1)) break;
        if (!getline(arquivo, status1)) break;

        tarefas.push_back(tarefas1);
        descricao.push_back(descricao1);
        prioridade.push_back(prioridade1);
        status.push_back(status1);
    }

    arquivo.close();
}
// ---------- Concluir tarefa ----------

void concluirTarefas(vector<string>& tarefas,
                     vector<string>& status,
                     vector<string>& prioridade,
                     vector<string>& descricao) {

    string tarefa;
    bool encontrado = false;

    if (tarefas.empty()) {
        cout << "\nNenhuma tarefa cadastrada!\n";
        return;
    }

    cout << "\nQual tarefa deseja concluir?\n";
    getline(cin, tarefa);

    while (tarefa.find_first_not_of(" ") == string::npos) {
        cout << "Nao aceitamos espacos em branco.\n";
        cout << "Escreva novamente: ";
        getline(cin, tarefa);
    }

    for (int i = 0; i < tarefas.size(); i++) {

        if (tarefas[i].find(tarefa) != string::npos) {

            encontrado = true;

            if (status[i] == "concluida") {
                cout << "\nTarefa ja concluida!\n";
            } else {
                status[i] = "concluida";
                cout << "\nTarefa concluida com sucesso!\n";
            }

            salvarTarefas(tarefas, descricao, prioridade, status);
            break;
        }
    }

    if (!encontrado) {
        cout << "\nTarefa nao encontrada!\n";
    }
}

// ---------- Reabrir tarefa ----------

void reabrirTarefas(vector<string>& tarefas,
                    vector<string>& descricao,
                    vector<string>& prioridade,
                    vector<string>& status) {

    string tarefa;
    bool encontrado = false;

    if (tarefas.empty()) {
        cout << "\nNenhuma tarefa cadastrada!\n";
        return;
    }

    cout << "\nQual tarefa deseja reabrir?\n";
    getline(cin, tarefa);

    while (tarefa.find_first_not_of(" ") == string::npos) {
        cout << "Nao aceitamos espacos em branco.\n";
        cout << "Escreva novamente: ";
        getline(cin, tarefa);
    }

    for (int i = 0; i < tarefas.size(); i++) {

        if (tarefas[i].find(tarefa) != string::npos) {

            encontrado = true;

            if (status[i] == "concluida") {
                status[i] = "pendente";
                cout << "\nTarefa reaberta com sucesso!\n";
            } else {
                cout << "\nA tarefa ja esta pendente!\n";
            }

            salvarTarefas(tarefas, descricao, prioridade, status);
            break;
        }
    }

    if (!encontrado) {
        cout << "\nTarefa nao encontrada!\n";
    }
}

// ---------- Remover tarefa ----------
void removerTarefas(vector<string>& tarefas,
                    vector<string>& descricao,
                    vector<string>& prioridade,
                    vector<string>& status) {

    string tarefa;
    bool encontrado = false;

    if (tarefas.empty()) {
        cout << "\nNenhuma tarefa cadastrada!\n";
        return;
    }

    cout << "\nQual tarefa deseja remover?\n";
    getline(cin, tarefa);

    while (tarefa.find_first_not_of(" ") == string::npos) {
        cout << "Nao aceitamos espacos em branco.\n";
        cout << "Escreva novamente: ";
        getline(cin, tarefa);
    }

    for (int i = 0; i < tarefas.size(); i++) {

        if (tarefas[i].find(tarefa) != string::npos) {

            encontrado = true;

            cout << "\nDeseja remover " << tarefas[i] << "? [s/n]: ";

            char opc;
            cin >> opc;
            cin.ignore(1000, '\n');

            if (opc == 's' || opc == 'S') {

                tarefas.erase(tarefas.begin() + i);
                descricao.erase(descricao.begin() + i);
                prioridade.erase(prioridade.begin() + i);
                status.erase(status.begin() + i);

                salvarTarefas(tarefas, descricao, prioridade, status);

                cout << "\nTarefa removida com sucesso!\n";

            } else {
                cout << "\nOperacao cancelada.\n";
            }

            break;
        }
    }

    if (!encontrado) {
        cout << "\nTarefa nao encontrada!\n";
    }
}


// ---------- Estatisticas ----------

void estatisticas(vector<string>& tarefas,
                  vector<string>& prioridade,
                  vector<string>& status) {

    int n1 = 0, n2 = 0, n3 = 0, n4 = 0, n5 = 0;

    cout << "\n========== ESTATISTICAS ==========\n";

    for (int i = 0; i < tarefas.size(); i++) {

        if (status[i] == "concluida") {
            n1++;
        }

        if (status[i] == "pendente") {
            n2++;
        }

        if (prioridade[i] == "alta") {
            n3++;
        }

        if (prioridade[i] == "media") {
            n4++;
        }

        if (prioridade[i] == "baixa") {
            n5++;
        }
    }

    cout << "Quantidade total de tarefas: " << tarefas.size() << endl;
    cout << "Tarefas concluidas: " << n1 << endl;
    cout << "Tarefas pendentes: " << n2 << endl;
    cout << "Prioridade alta: " << n3 << endl;
    cout << "Prioridade media: " << n4 << endl;
    cout << "Prioridade baixa: " << n5 << endl;
}


// ---------- Filtrar por prioridade ----------

void Prioridade(vector<string>& tarefas,
                vector<string>& descricao,
                vector<string>& prioridade,
                vector<string>& status) {

    int prioridade1;
    char opc = 's';

    if (tarefas.empty()) {
        cout << "\nNenhuma tarefa cadastrada!\n";
        return;
    }

    while (opc == 's' || opc == 'S') {

        cout << "\nQual prioridade deseja visualizar?\n";
        cout << "1 - Alta\n";
        cout << "2 - Media\n";
        cout << "3 - Baixa\n";

        cout << "Escolha: ";
        cin >> prioridade1;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nDigite apenas numeros!\n";
            continue;
        }

        cin.ignore(1000, '\n');

        if (prioridade1 < 1 || prioridade1 > 3) {
            cout << "\nOpcao invalida!\n";
            continue;
        }

        bool encontrado = false;
        string prioridadeEscolhida;

        switch (prioridade1) {

            case 1:
                prioridadeEscolhida = "alta";
                break;

            case 2:
                prioridadeEscolhida = "media";
                break;

            case 3:
                prioridadeEscolhida = "baixa";
                break;
        }

        for (int i = 0; i < tarefas.size(); i++) {

            if (prioridade[i] == prioridadeEscolhida) {

                cout << "\nNome: " << tarefas[i] << endl;
                cout << "Descricao: " << descricao[i] << endl;
                cout << "Prioridade: " << prioridade[i] << endl;
                cout << "Status: " << status[i] << endl;

                encontrado = true;
            }
        }

        if (!encontrado) {
            cout << "\nNenhuma tarefa encontrada nessa prioridade!\n";
        }

        cout << "\nDeseja filtrar novamente? [s/n]: ";
        cin >> opc;
        cin.ignore(1000, '\n');
    }
}


// ---------- Excluir todas as tarefas ----------

void excluirTarefas(vector<string>& tarefas,
                    vector<string>& descricao,
                    vector<string>& prioridade,
                    vector<string>& status) {

    char opc;

    if (tarefas.empty()) {
        cout << "\nNenhuma tarefa cadastrada!\n";
        return;
    }

    cout << "\nVoce realmente deseja excluir todas as tarefas? [s/n]: ";
    cin >> opc;
    cin.ignore(1000, '\n');

    if (opc == 's' || opc == 'S') {

        tarefas.clear();
        descricao.clear();
        prioridade.clear();
        status.clear();

        salvarTarefas(tarefas, descricao, prioridade, status);

        cout << "\nTodas as tarefas foram excluidas!\n";

    } else {
        cout << "\nOperacao cancelada.\n";
    }
}