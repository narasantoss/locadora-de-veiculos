# Locadora de Veículos

Sistema de locadora feito em C, que funciona pelo terminal. Dá para cadastrar veículos e clientes, alugar, devolver e consultar o histórico.

Foi o meu projeto final de Lógica de Programação, no curso de Análise e Desenvolvimento de Sistemas do IFSP. A proposta era controlar a frota, os clientes e os aluguéis sem perder os dados ao fechar o programa. Desenvolvi sozinha.

## O que ele faz

- **Veículos:** cadastra, lista e busca pela placa
- **Clientes:** cadastra, lista e busca pela CNH
- **Locações:** aluga, calcula o valor total, registra a devolução e mostra o histórico
- **Relatórios:** veículos disponíveis e locações ativas

O programa não aceita placa ou CNH repetida, nem deixa alugar um carro que já está alugado.

## Exemplo

```text
==============================
     LOCADORA DE VEICULOS     
==============================
1 - Veiculos
2 - Clientes e Relatorios
3 - Locacoes
0 - Sair
Opcao: 3

=== LOCACOES ===
1 - Nova locacao
2 - Devolver veiculo
3 - Historico de locacoes
0 - Voltar
Opcao: 1
CNH do cliente: 12345678900
Placa do veiculo: ABC1D23
Quantidade de dias: 3
Locacao realizada! Valor total: R$ 271.50
```

## Como rodar

Você precisa de um compilador C, como o GCC.

```bash
gcc projetoFinal.c -o locadora
```

No Windows, execute com `locadora`. No Linux ou no Mac, com `./locadora`.

## O que usei de C

- `struct` para veículos, clientes e locações
- Vetores e funções
- Ponteiros, na leitura dos dados do cliente
- Arquivos binários (`.dat`) para guardar os cadastros entre uma execução e outra
- Arquivo de texto (`registro_sistema.txt`) para registrar cada salvamento

## Próximos passos

- [ ] Tratar letras digitadas nos menus
- [ ] Editar e excluir cadastros
- [ ] Validar ano e valor da diária
