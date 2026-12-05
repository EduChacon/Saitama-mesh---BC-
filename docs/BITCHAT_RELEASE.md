# Saitama + Bitchat

Saitama (sistema para T-Deck e Cardputer ADV sobre o MeshCore) com a ponte Bitchat embutida.
**Versão experimental:** compila para as duas placas; o único ensaio em aparelho registrado aqui é o
do Cardputer ADV, logo abaixo.

> **Cardputer ADV: não use a versão com ponte por enquanto.** Ensaiada em aparelho em 2026-11-16, a
> `saitama-cardputer-adv-bitchat` fica com cerca de 4 KB de memória livre: os ajustes travam ao abrir,
> e a ponte não consegue iniciar (o canal `bitchat` não aparece). O Cardputer não tem memória extra
> (PSRAM), e o Bluetooth ligado, que a ponte exige, já deixa o Saitama no limite. Para destravar,
> grave o Saitama sem a ponte (ambiente `cardputer-adv` deste repositório, ou o Saitama original) na
> forma `….bin`, em `0x10000`: contatos, canais e ajustes ficam. Trocar `"bluetooth"` no
> `/ops/settings.json` do cartão SD não adianta: o aparelho lê os ajustes da memória interna (NVS) e
> só recorre ao cartão quando eles faltam. Sem regravar, resta uma tentativa, se o terminal ainda
> abrir: `set bt off` desliga o Bluetooth e grava a escolha (não ensaiado no Cardputer).
> Para ter a ponte no Cardputer, use o firmware MeshCore com ponte
> ([`M5Stack_Cardputer_ADV_companion_radio_ble_bitchat`](https://github.com/EduChacon/Meshcore-Bitchat/releases)).
> No T-Deck Plus, que tem PSRAM, a falta de memória não é esperada, mas a versão com ponte ainda não
> foi ligada nele.

## Arquivos

**Confira o nome do seu aparelho antes de gravar.**

- `saitama-t-deck-plus-bitchat-…`: LilyGo T-Deck e T-Deck Plus (16 MB).
- `saitama-cardputer-adv-bitchat-…`: M5Stack Cardputer ADV com Cap LoRa-1262 (8 MB).
- `…-merged.bin`: aparelho novo ou vindo de outro sistema; apagar a memória e gravar em `0x0`.
- `….bin`: aparelho que já roda o Saitama; gravar em `0x10000`, mantendo os dados.
- `SHA256SUMS`: somas de conferência.

## O que faz

- Texto público do `#mesh` do Bitchat sai no canal `bitchat` do MeshCore como `apelido: texto`.
- Texto do canal `bitchat` chega aos telefones Bitchat próximos como `[MC nome] texto`.
- Texto trazido por uma ponte Meshtastic–Bitchat (`[MT nome] texto`) também sai no canal.
- A ponte cria o canal sozinha; `!bridge` em qualquer canal mostra o estado.

## Avisos

- **Rádio:** em instalação nova, sai na convenção da comunidade MeshCore Brasil (923,125 MHz,
  62,5 kHz, SF 8, CR 4/8, _path hash_ de 2 bytes). Um aparelho com ajustes já salvos mantém os
  dele; confira antes de transmitir. Na primeira partida de um aparelho sem nada gravado, o Saitama
  não manda o anúncio de partida, para dar tempo de conferir (o anúncio automático periódico, se
  ligado, e a ponte continuam).
- O aplicativo _BT Foxhunt_ não faz parte destas versões.
- Com o Bluetooth ligado o aparelho não repousa, e a bateria dura menos.
- **O modo econômico da ponte passou a ser opcional e vem desligado** (`!bridge economy on` liga,
  `!bridge economy off` desliga; a escolha fica gravada). Na versão anterior ele era automático.
  Ligado, sem telefone Bitchat por três minutos a ponte anuncia-se mais devagar, e tanto o Bitchat
  quanto o aplicativo MeshCore podem demorar mais para encontrar o aparelho.
- Um telefone já pareado com o Saitama original precisa parear de novo.

## Novidade desta versão

Ponte MeshCore `bitchat1.2.3`, com as correções de uma revisão geral de segurança e de funcionamento,
e correções do próprio Saitama apontadas na mesma revisão. **Não foi ligada no T-Deck nem no
Cardputer;** passou nos testes em computador e compila para as duas placas.

A ponte foi conferida, pela leitura do código e sem aparelho, com o Bitchat 2.1.3 para iPhone e
2.2.0 para Android. Limites achados (itens o a q dos limites conhecidos, no README da ponte): o
filtro de spam desses aplicativos (iPhone 2.1.1 ou posterior, Android 2.1.0 ou posterior), ligado de
fábrica, oculta sem avisar parte do texto que vem do LoRa quando o canal está movimentado ou quando
a ponte entrega o histórico (para ver tudo, desligue o "filtro de spam" na tela de informações do
aplicativo); o iPhone 2.0.0 e o 2.1.0 assinam mensagens de certos tamanhos de um modo que a ponte
não confere (convém atualizar o aplicativo); e o iPhone, desde o 2.0.0, pode mostrar uma mensagem
privada a outro celular como "Levada por um amigo que talvez encontre o destinatário" sem que a
ponte a leve.

- **Ponte (`bitchat1.2.3`):**
  - **texto público do Android chega ao LoRa:** o Bitchat do Android escreve o texto público para o
    endereço de todos, e a ponte o tratava como mensagem a uma pessoa: o texto público, os comandos
    `!ponte`, o histórico e os pagamentos Cashu que partiam de um Android não passavam;
  - **texto longo do Bitchat chega ao LoRa:** o aplicativo comprime o texto a partir de 100 bytes, e
    a ponte descartava todo texto comprimido sem contar a perda; agora descomprime antes de ler o
    comando e de dividir em até três partes;
  - **ponte em espera continua no túnel** (antes, descartava o que chegava pelo túnel);
  - **resposta de um contato só com `@apelido`:** o que um favorito escreve ao aparelho sem o
    `@apelido` fica só no aparelho, e não vai mais ao último celular que lhe escreveu; a primeira
    mensagem a cada contato leva `(responda com @ana)`; tentativas com nome errado contam no limite;
    a resposta com o nome da dica chega mesmo quando o apelido tem colchetes, dois-pontos ou mais de
    25 bytes, e dois apelidos que ficam iguais assim levam o começo do ID (`@ana#1a2b`), que chega só
    àquele celular (a nenhum, se outro tiver nome e começo de ID iguais); sem ele, vale o nome mais
    longo (`@Ana Paula SP` chega a `Ana Paula [SP]`, não a `Ana Paula`); entre dois celulares com
    esse nome, recebe o que escreveu ao contato nos últimos 30 minutos, e nenhum quando os dois
    escreveram (ou nenhum); e o nome mais longo não leva a mensagem quando um celular de nome mais
    curto escreveu ao contato, mesmo que o de nome mais longo também tenha escrito (vale então o nome
    com o começo do ID); quem escreveu guarda por 30 minutos o lugar na lista da ponte e o próprio
    ID, que nenhum aparelho anuncia com outra chave nesse tempo, e nenhuma conversa em curso cede o
    lugar (a ponte guarda oito, no máximo quatro de cada celular; com as oito em curso, ou com quatro
    do próprio celular, a mensagem a um contato novo espera); duas identidades, que podem estar num
    só aparelho, ainda ocupam as oito e fazem os outros esperarem enquanto continuarem escrevendo e
    até 30 minutos depois;
  - **mensagem ao LoRa só de quem está conectado:** a conversa privada prova o ID do celular, mas não
    a chave nem o apelido anunciados com ele; um aparelho que anunciasse antes o ID de um celular,
    com chave e apelido seus, fazia a mensagem do celular sair com o apelido do aparelho. Agora só
    manda mensagem ao LoRa o celular conectado direto à ponte, cujo último anúncio direto chegou pela
    mesma conexão da conversa privada; os demais recebem `Conecte o Bitchat direto a esta ponte e
    tente de novo em instantes.`; a confirmação mostra o apelido com que a mensagem saiu (`Enviado a
    Fulano pelo LoRa como [Bitchat ana].`); limite conhecido: a ponte só sabe que um pacote veio
    direto pela contagem de saltos, que o Bitchat não assina, e um aparelho conectado que fique no
    caminho de um celular e repasse os pacotes dele como diretos ainda faz a mensagem sair com o
    apelido do aparelho e pode receber a resposta escrita ao apelido verdadeiro do celular (itens m
    e n dos limites conhecidos, no README da ponte);
  - **quebras de linha viram espaços** no texto público, para que ninguém forje uma segunda linha
    com outro remetente, também os separadores de linha do Unicode e nos apelidos, recados, `sos` e
    mensagens diretas, nos dois sentidos; linhas da ponte Meshtastic saem como
    `MT nome@ponte: texto`; em espera, um texto com quebra de linha não tira mais a ponte da espera,
    também diante de uma ponte de versão anterior; um recado gravado antes com quebras é limpo ao
    ligar;
  - **respostas em português** para `!ponte on`, `off`, `local`, `lora`, `reset` e o estado (agora em
    duas mensagens, para caber inteiro);
  - **PIN do Bluetooth:** depois de três pareamentos errados, o aparelho para de aceitar pareamento
    por dez minutos; depois de seis desde que ligou, só depois de reiniciar; contam todas as falhas,
    qualquer que seja o PIN digitado, em qualquer conexão e por mais que o pareamento demore, e também
    o pareamento abandonado ou feito sem PIN: qualquer pessoa ao alcance consegue fechar o pareamento
    até o reinício (os celulares já pareados continuam conectando); a volta de um celular já pareado
    não zera a contagem, e um celular cujo pareamento o aparelho esqueceu não conta como tentativa; na
    pausa, o aparelho pede um PIN que ninguém conhece: a tentativa feita nesse tempo não conta (também
    a do dono, que deve esperar o fim da pausa, salvo se o celular dele já estava conectado sem parear
    quando outro aparelho recebeu o PIN), e um pareamento que acerte esse PIN (uma chance em um milhão
    por tentativa) é desfeito, embora alcance o aparelho por um instante antes disso; a contagem não
    sobrevive a um reinício;
  - **conexão do aplicativo:** a última conexão Bluetooth livre fica para o aplicativo MeshCore, que
    antes podia ficar de fora com três telefones Bitchat conectados;
  - **enxurradas de pacotes** não param mais a ponte, nem a fazem assinar respostas a pagamentos
    inventados (nem aos que chegam com data antiga); um pagamento atrasado segue as regras de um novo,
    e cada pagamento tem uma resposta só, também quando uma cópia chega repassada com outro número de
    saltos (a mesma mensagem com outro número de pagamento é respondida à parte e conta no limite de
    respostas, como a cópia que chega depois de 245 segundos); depois de 49 dias
    ligado, as esperas da ponte, a lista do `quem`, o recado da casa, a presença dos celulares e a
    dica `(responda com @...)` não voltam mais sozinhos;
  - **lista de pessoas:** o aparelho que pega o número de conexão de um celular que acabou de sair
    não toma o ID dele; uma conexão ocupa no máximo duas identidades de celular presente, e um
    número de conexão não passa de quatro em três minutos (quem conecta e desconecta várias vezes,
    com identidades novas, não enche a lista); chegando a quatro, cede o lugar de presente a
    identidade mais nova de uma conexão anterior, que guarda o ID pelos três minutos enquanto
    continuar na lista, e o celular que chega não fica de fora por causa delas; uma identidade antiga
    anunciada numa conexão nova conta como nova.
- **Hora fora do intervalo:** acertar a hora à mão (Ajustes, `time` no terminal ou o aplicativo)
  recusa uma hora anterior à compilação ou mais de dez anos depois dela, e diz por quê. Antes, um ano
  digitado com dois dígitos ficava guardado e travava a ponte. Uma hora errada que já tenha ficado
  guardada é corrigida ao acertar a hora certa pelos Ajustes, pelo `time` ou pelo GPS; pelo
  aplicativo, só quando o relógio do aparelho está atrasado (o aplicativo não atrasa o relógio).
- **Favoritos pela chave inteira:** o recado `@Nome` do Bitchat só vai a um favorito cuja chave
  pública inteira confere (antes, bastavam os 4 primeiros bytes).
- **Canais apagados:** apagar um canal pela lista do Chat agora o tira do rádio, como já fazia pelos
  Ajustes, e a posição dele na tabela do MeshCore é reaproveitada (antes, cada exclusão gastava uma
  das dez). Apagar o canal da ponte passa a ponte para "só Bitchat", em vez de recriá-lo.
- **Identidade restaurada** (cópia do cartão SD ou senha de armazenamento) renova também a identidade
  da ponte, como já acontecia ao gerar uma nova.
- **Respostas da ponte** são reconhecidas por marca própria, e não pelo nome `bridge`: um contato com
  esse nome é tratado como qualquer outro.
- **Ajustes que não puderam ser gravados** na memória interna (cheia, por exemplo) agora aparecem no
  registro como falha, em vez de "salvos".
- **Terminal:** `set bt on|off` liga ou desliga o Bluetooth, para quando a tela de Ajustes não abre.
- **Cardputer ADV:** o contador de falhas de memória do Saitama volta a funcionar com a ponte (a ponte
  substituía o registro dele).
- **Compilação no GitHub:** ações e `esptool` fixados por versão exata; uma publicação em andamento
  não é mais cancelada por outro envio.

## Versão anterior

Ponte MeshCore `bitchat1.2`.

- **Túnel: a pessoa do outro lado fica na lista do Bitchat.** O Bitchat tira da lista, 60 segundos
  depois, quem chega retransmitido, e não manda mensagem privada a quem não está nela. Enquanto houver
  celular perto das duas pontes, a própria ponte manda agora a presença a cada 40 segundos (um
  celular por ponte na configuração de rádio brasileira), e a conversa privada abre sem esperar
  minutos.
  Quem está numa conversa pelo túnel vai primeiro nesse ritmo.
- **Custo:** cerca de 5% a 8% do tempo do canal por celular nesse ritmo (estimativa, maior com canal
  movimentado); a presença só sai quando sobra folga no limite de rádio da ponte.
- **Segurança (revisão geral):**
  - quem pareia pelo Bluetooth sem o PIN não recebe mais os dados do aplicativo MeshCore (canais e
    suas chaves, contatos, mensagens) nem toma o lugar dele;
  - a hora da ponte: vale um voto por conexão Bluetooth, e uma conexão só não a leva mais para longe
    da hora dos celulares; um celular corrige a hora vinda dos anúncios do LoRa nos dois sentidos;
  - uma "ponte" falsa no Bluetooth segura o texto público por um minuto no máximo;
  - outro aparelho não toma mais a identidade de um celular presente; se a tomou antes de ele chegar,
    perde-a 3 minutos depois de parar de se anunciar;
  - pagamentos vindos do LoRa não enchem mais a lista de celulares da ponte.
- **Cardputer ADV:** se o cartão SD guardar mais contatos ou repetidores do que a versão com ponte
  comporta (60 e 30), a lista do cartão não é mais regravada pela metade; nesse caso, as mudanças
  feitas na lista valem só até desligar.
- **Não foi ligado no T-Deck nem no Cardputer.**

## Versões anteriores

Ponte MeshCore `bitchat1.1`. É a primeira versão do Saitama com ponte publicada como versão normal,
e não como pré-lançamento.

- **Túnel: a conversa abre mais depressa.** O Bitchat do iPhone desiste de abrir uma conversa
  privada em cerca de 10 segundos, e pelo túnel a abertura vai e volta pelo LoRa. Agora os pedaços
  da abertura saem assim que o rádio fica livre.
- **Contadores do túnel:** `!bridge` mostra `Tunnel: out N, in M, far phones K`.
- **Configurações pelo Bitchat:** um comando de configuração escrito no `#mesh` recebe o aviso de
  que só o dono do rádio muda isso.
- O túnel foi ensaiado pelo autor com a ponte MeshCore (Heltec V3 e T1000-E); **no T-Deck e no
  Cardputer, não foi ligado.**

Ponte MeshCore `bitchat1.0`, a versão revisada por inteiro. **As mudanças não foram ligadas no
T-Deck nem no Cardputer;** a ponte foi ensaiada pelo autor num Heltec V3 e num T1000-E.

- **Túnel ligado de fábrica:** conversa privada entre celulares perto de pontes diferentes, pelo
  LoRa. Com ele, o apelido de quem está perto do aparelho vai pelo LoRa; `!bridge tunnel off` (ou
  `!ponte túnel off`) desliga.
- **Túnel com a ponte em reserva:** quando duas pontes se ouvem pelo Bluetooth, a reserva para o
  texto público não para mais o túnel (visto em aparelho, com a ponte MeshCore).
- **Ajuda nas duas línguas:** `!ponte ajuda` ou `!bridge help` no aparelho; `ajuda` ou `help` na
  conversa privada com a ponte, no Bitchat.
- **Hora por um rádio só,** quando a ponte não tem nenhuma.

Ponte MeshCore `bitchat0.25`: correções do primeiro ensaio em aparelho das conversas privadas.

- **Resposta abaixo da pergunta.** Na conversa privada com a ponte, cada resposta aparecia acima da
  pergunta, porque o relógio da ponte pode ficar até um segundo atrás do celular e o Bitchat ordena a
  conversa pelo horário. A resposta agora sai com horário posterior ao da pergunta.
- **Configurações só pelo dono.** `túnel on` escrito no Bitchat devolvia o estado da ponte. As
  configurações nunca mudam pelo Bitchat; a ponte agora diz isso. A mensagem cita o aplicativo
  MeshCore; no Saitama, os comandos `!bridge` são digitados no próprio aparelho, em qualquer canal.
- As demais correções da `bitchat0.25` são dos rádios nRF52 e não se aplicam ao T-Deck nem ao
  Cardputer. **Não foi ligado em aparelho.**

Ponte MeshCore `bitchat0.24`, pensada para ficar meses sem troca. **Nada do que é novo foi ligado
em aparelho;** passou nos testes em computador e compila para as duas placas.

- **Conversa privada com a ponte.** No Bitchat, a ponte aparece na lista de pessoas como
  `LoRa bridge` e quatro caracteres; abre-se com ela uma conversa privada como com qualquer pessoa.
  Ali basta a palavra (`bateria`, `quem`, `guia`, `teste`, `recado <texto>`, `sos <texto>`, ou
  `ponte` para o estado), e a resposta sai só nessa conversa. A criptografia é a mesma das conversas
  entre telefones (Noise).
- **Mensagem a um contato do LoRa.** Na conversa privada com a ponte, `@Fulano texto` vai ao contato
  Fulano do aparelho como mensagem direta do MeshCore, com o apelido de quem escreveu, **só se
  Fulano tiver a estrela de favorito na tela _Contacts_ do Saitama** (e não estiver bloqueado). A
  resposta dele aparece no chat do aparelho, como sempre, e volta à mesma conversa do Bitchat em até
  30 minutos, ou a qualquer hora quando começa com `@apelido`. Se o celular estiver longe, a resposta
  espera até 24 horas. A ponte lê essas mensagens (não é ponta a ponta). `!bridge dm off` (ou
  `!ponte privado off`) desliga.
- **Conversa privada entre celulares de casas diferentes**, de ponta a ponta, pelo LoRa: com
  `!bridge tunnel on` (ou `!ponte túnel on`) nas pontes das duas casas, cada celular vê no Bitchat
  quem está perto da outra ponte e conversa com ele no privado. As pontes só carregam os pacotes
  criptografados. Vem desligado, porque gasta tempo do canal compartilhado.
- **Hora pelos anúncios do LoRa.** Sem telefone ou GPS com hora, a ponte acerta a sua pelo maior
  grupo de rádios MeshCore ao alcance que concordam entre si (pelo menos dois). O relógio do
  aparelho não é alterado.

- **Pagamentos Cashu pelo LoRa** (ponte MeshCore `bitchat0.23`, que reúne as `bitchat0.20` a
  `0.23`): um token Cashu colado no chat público do Bitchat perto do aparelho vai pelo LoRa, em
  pedaços, até outra ponte, que o entrega aos telefones Bitchat perto dela. O token chega inteiro ou
  não chega: nenhum pedaço avulso vai ao Bitchat nem ao chat do aparelho, e quem pagou recebe no
  `#mesh` a confirmação assinada pelo rádio de destino (ou o aviso de que o token continua com ele).
  Guia e roteiro de ensaio no
  [CASHU.md](https://github.com/EduChacon/Meshcore-Bitchat/blob/main/docs/bitchat/CASHU.md).
- **Nenhum pedaço de token do LoRa chega ao Bitchat** como texto comum.
- **Bluetooth reiniciado:** se a pilha do Bluetooth recomeçar, a ponte recomeça com ela, em vez de
  ficar calada.
- **T-Deck Plus:** os buffers da ponte passam para a PSRAM; a RAM interna fica para o Bluetooth, o
  AES dos canais e o cartão SD.
- **Só compilado e testado no computador; os pagamentos não foram ensaiados em aparelho.** Ensaio no
  GitHub e compilação local das duas placas aprovados antes da publicação.

- **`!bridge position on`** (ponte MeshCore `bitchat0.13`), enviado no aparelho: o socorro pedido
  pelo Bitchat passa a levar a posição do GPS, sem ligar o compartilhamento de localização. Pensado
  para trilha. `!bridge position off` desliga; vem desligado. Ensaio no GitHub e compilação local
  das duas placas aprovados antes da publicação.
- **Correções de segurança e de privacidade** (ponte MeshCore `bitchat0.12`), a partir de uma
  revisão do código: o socorro pedido pelo Bitchat só leva a posição se o compartilhamento de
  localização estiver ligado; `!ponte radios` só responde no aparelho; o recado só é trocado por um
  telefone ligado diretamente; as respostas da ponte não vão ao cartão SD; uma identidade nova do
  aparelho renova a da ponte; a biblioteca de mapas passa a ser compilada numa versão fixa.
  Ensaio no GitHub e compilação local das duas placas aprovados antes da publicação.
- **Funções da casa** (ponte MeshCore `bitchat0.11`), por comando no aparelho ou no `#mesh` do
  Bitchat: `!bridge prefix on`/`off`, `!ponte recado <texto>`, `!ponte bateria` (com aviso de
  bateria baixa), `!ponte radios`, `!ponte sos <texto>` (com a posição do GPS, se houver) e
  `!ponte teste`. Só simuladas e compiladas; o código passou por duas revisões independentes, e
  as falhas achadas foram corrigidas antes da publicação.
- **Menu de ajustes:** linhas **Bitchat** (modo da ponte) e **Bitchat saver** (modo econômico),
  sem precisar dos comandos.
- **Histórico, segunda parte:** a ponte guarda também o que os telefones escrevem no `#mesh` perto
  do aparelho, para quem chega depois (só aparece para quem já conheceu o autor).
- Das versões anteriores: `!ponte quem` (nomes ouvidos no LoRa), histórico do texto do LoRa e
  `!ponte guia`.
