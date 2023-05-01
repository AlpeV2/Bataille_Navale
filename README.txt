# La_Bataille_Navale
Projet réalisé pour l'UE LIFAPCD, ce projet est réalisé par : 
-KARANFIL ALpay p2103842
-TEKIN Emir p1801171
-GUEDJALI Enes p2001412
Le projet consiste au jeu de la Bataille Navale.



```
cd existing_repo
git remote add origin https://forge.univ-lyon1.fr/p1801171/la_bataille_navale.git
git branch -M main
git push -uf origin main
```

## Collaborer avec son équipe

- [ ] [Invite team members and collaborators](https://docs.gitlab.com/ee/user/project/members/)
- [ ] [Create a new merge request](https://docs.gitlab.com/ee/user/project/merge_requests/creating_merge_requests.html)
- [ ] [Automatically close issues from merge requests](https://docs.gitlab.com/ee/user/project/issues/managing_issues.html#closing-issues-automatically)
- [ ] [Enable merge request approvals](https://docs.gitlab.com/ee/user/project/merge_requests/approvals/)
- [ ] [Automatically merge when pipeline succeeds](https://docs.gitlab.com/ee/user/project/merge_requests/merge_when_pipeline_succeeds.html)

## Test and Deploy

Use the built-in continuous integration in GitLab.

- [ ] [Get started with GitLab CI/CD](https://docs.gitlab.com/ee/ci/quick_start/index.html)
- [ ] [Analyze your code for known vulnerabilities with Static Application Security Testing(SAST)](https://docs.gitlab.com/ee/user/application_security/sast/)
- [ ] [Deploy to Kubernetes, Amazon EC2, or Amazon ECS using Auto Deploy](https://docs.gitlab.com/ee/topics/autodevops/requirements.html)
- [ ] [Use pull-based deployments for improved Kubernetes management](https://docs.gitlab.com/ee/user/clusters/agent/)
- [ ] [Set up protected environments](https://docs.gitlab.com/ee/ci/environments/protected_environments.html)

***
## Nom
Le projet se nomme "Bataille Navale", car il est basé sur le jeu de société "la Bataille Navale", en reprenant les règles de base du jeu. 

## Description
Le projet consiste à pouvoir jouer à la bataille navale. Le tout en reprenant certaines règles du jeu et en rajoutant d'autres fonctionnalitées en plus. les règles sont les mêmes que le jeu classique, tout d'abord nous devons choisir le preset qui nous interesse. Ce preset permettra de regler le nombre de bateaux, leurs largeurs et leurs longueurs. Puis viens la phase de préparation pendant laquelle nous devons placer nos bateaux. Ensuite le jeu peut commencer, l'utilisateur aura le droit à un tir par tour, puis cela sera le tour de l'ordinateur. Le but est le même que tous les autres jeux, détruire l'ensemble des bateaux adverses avant que les notres ne soient détruit.
La particularité du jeu est qu'il possible de jouer sous 2 formes, la première étant le mode texte. Comme son nom l'indique, il y aura toute l'interface du jeu mais en mode texte qui sera affiché dans le terminal. La seconde forme est le mode graphique. Le jeu se lance via SDL avec une fenêtre graphique. Il est important d'avoir installé au préalable la bibliothèque SDL2, sinon il est impossible de lancer le jeu en mode graphique. Le mode graphique est quasimment similaire au mode texte sauf qu'il ne possède aucune saisie, il suffit seulement de cliquer avec la souris. De plus il existe un autre exécutable qui permet de lancer la série de test de régression. Ces tests de régressions permettent de tester l'ensemble des fonctions/procédures des différentes classes pour savoir si elles font ce qui est demandé. En aucun cas ces tests n'influent sur le jeu, donc il est possible de lancer le jeu, puis de lancer les tests.    


## Explication de l'archive
L'archive se décompose en plusieurs répertoires voici la liste des répertoires avec leurs contenus et explications : 
- ./bin, ce répertoire contient tous les exécutables pour lancer le projet

- ./data, ce répertoire contient toutes les images et les sons pour le bon fonctionnement du jeu en mode graphique

- ./doc, ce répertoire contient l'ensemble de la documentation qui est répartis en différents répertoires :
    -./doc/bataille_navale.doxy, qui permet de configurer les paramètres de la génération de la documentation
    -./doc/html, ce réprtoire contient l'ensemble des fichiers pour le fonctionnement de la génération du site sur internet
    -./doc/oral.pdf, ce pdf contient les slides pour la présentation orale
    -./doc/diagramme_classe.pdf, ce pdf contient le diagramme des classes mise-à-jours avec les classes de notre projet
    -./doc/Gantt.pdf, ce pdf contient le diagramme de Gantt mis-à-jours par rapport à notre avancé et notre retard sur le diagramme      initiale

- ./obj, ce répertoire contient tous les fichiers géneré pas la makefile pour créer les exécutables.

- ./src, ce répertoire contient l'ensemble des fichiers codes qui sont répartis en différents répertoires : 
    -./src/core, ce répertoire contient l'ensemble des fichiers noyaux du projet (.h/.cpp)
    -./src/sdl, ce répertoire contient l'ensemble des fichiers pour le déroulement du jeu en mode graphique (SDL)
    -./src/txt, ce répertoire contient l'ensemble des fichiers pour le déroulement du jeu en mode texte


## Badges
Il n'y pas de badges a présenter pour ce projet. 

## Visuels
Il n'y pas de visuel pour le jeu, seulement des images (sprites) utilisé pour la version graphique du jeu. La version en mode texte quant à elle n'utilise pas d'image.

## Installation
Il est important d'installer la bibliothèque SDL2 pour profiter pleinement du projet et surtout pour pouvoir jouer en mode graphique. Pour toute question vis-à-vis de SDL voici le lien du site de la bibliothèque : http://www.libsdl.org/ , vous pourrez trouver comment installer la bibliothèque sur Linux ou bien Windows. 

## Utillisation et compilation
L'utilisation est assez simple. Il n'est possible que d'effectuer 4 actions qui sont les suivantes : 
- Génerer la document Doxygen, via la commande ./make docu, cela ouvrirera directement Firefox avec le site doxy en rapport avec le projet. 
- Exécuter les tests de regréssion, via la commande ./make puis ./bin/test, cela permet de vérifier si l'entierté des classes sont bien fonctionelles ou bien de ne choisir qu'une seule parmis les autres.
- Lancer le jeu en mode texte, via la commande ./make puis ./bin/Bataille_Navale_txt, cela permet de lancer le jeu en mode texte dans son entierté. 
- lancer le jeu en mode graphique, via la commande ./make sdl puis ./bin/Bataille_Navale_sdl, cela permet de  lancer le jeu en mode graphique dans son entierté (IMPORTANT : avoir la bibliothèque SDL2).

## Support
S'il y a un quelconque soucis avec le projet, merci de nous remonter le problème afin qu'il soit corrigé le plus rapidement possible. 
Vous pouvez nous contactez via nos adresse mails respectives (merci de RESPECTER les règles de courtoisie). 

## Projet futur
Il est possible que le projet recoive différentes mise-à-jours au cours de durée de vie. Comme par exemple l'ajout d'une frappe spéciale, l'ajout de différent bateaux avec chacun leurs capacités ou bien une frappe meurtrière qui mettrait fin à la partie et bien plus encore. Quoi qu'il en soit il est toujours possible d'améliorer le jeu, voir de le rendre encore plus agréable qu'il ne l'était avant. Vous serez informé des nouvelles mise-à-jours.

## Soutien
Nous acceptons tous types de soutiens, bien que le soutiens des personnes qui croient en nous nous est amplement suffisant. Si vous pouvez essayer notre projet et nous laisser un avis critique, cela serait pour nous le plus grand soutien que nous pouvons avoir.

## Auteurs et remerciements
Un énorme merci à tout ceux qui nous ont aidé d'une manière ou d'une autre :
Adam,Abdé,Corentin,A.MEYER et aux autres professeurs. 
Les principaux auteurs du projets sont comme indiqué dans l'en-tête : 
KARANFIL Alpay, TEKIN Emir, GUEDJALI Enes

## Licence
Notre projet est ouvert de licence. Il n'y a aucune restriction à pouvoir utiliser notre projet tant que vous avez une autorisation de notre part. Afin que nous puissons savoir pour quel but notre projet peut-être utilisé. Merci de respecter nos choix vis-à-vis de la manière dont nous mettons a disposition notre projet. 

## Status du projet
Le projet a bien avancé, bien qu'il ne respecte pas le cahier des charges initials du à certaines complication et à plusieurs refontes du code pour que la partie SDL soit la plus simple possible (au niveau de l'implementation). 
Toutefois, plus de la moitié du projet a été respecté.Le projet a atteint un stade dans lequel il est possible de jouer au jeu, le tout en affrontant un ordinateur qui après avoir touhé un bateau va adopter le même raisonnement de tir que celui d'un humain. 
La partie se met fin dès que l'humain perd l'entièreté de sa flotte ou bien l'ordinateur. De plus il est possible de choisir différents preset, pour donner une re-jouabilité au jeu. 
Ces presets permettent de choisir le nombre de bateaux par défaut et leurs dimensions, à noter que l'ordinateur possèdera le même preset que le joueur a choisi.