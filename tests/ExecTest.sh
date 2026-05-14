#!/bin/bash 
#la premire ligne est importante pour que le script puisse être exécuté directement

set +e #pour que le script ne s'arrête pas à la première erreur

cd "$(dirname "$0")/.." #pour se placer dans le dossier  (a update si je met un dossier build)

TESTS=(
    "test_technologies" 
    "test_unit"
    "test_cities"
    "test_deplacement"
    "test_lists"
)

#Resultat 

FAILED = ()
PASSED = ()
TIMEOUTED = () #le () signifit que c'est un tableau

echo "nettoyage et build" #echo c'est un print globalement
make req > /dev/null #pour installer les dépendances nécessaires au projet et rediriger la sortie vers /dev/null pour ne pas afficher les messages d'installation


make clean > /dev/null #pour nettoyer les fichiers de build précédents > /dev/null pour ne pas afficher les messages de nettoyage 

make > /dev/null #pour construire le projet

echo "lancement des tests"

for test in "${TESTS[@]}"; do #pour chaque test dans le tableau TESTS (${@} pour tous les éléments du tableau et les guillemets pour gérer les espaces dans les noms de test)
    echo "Running $test..."
    timeout 5m "./tests/$test" #lancer le test avec un timeout de 5 minutes
    RESULT=$? #récupérer le code de retour du test #$? pour récupérer le code de retour de la dernière commande exécutée (le test dans ce cas) ()
    if [ $RESULT -eq 0 ]; then #si le test a réussi -eq pour comparer les nombres et $Reulst pour récupérer la valeur de la variable RESULT
        PASSED+=("$test") #ajouter le test à la liste des tests réussis
    elif [ $RESULT -eq 124 ]; then #si le test a été interrompu par le timeout
        TIMEOUTED+=("$test") #ajouter le test à la liste des tests timeoutés
    else #sinon, le test a échoué
        FAILED+=("$test") #ajouter le test à la liste des tests échoués
    fi #fi pour terminer la condition if
done


echo "Tests terminés."

echo ":white_check_mark: Tests réussis : ${#PASSED[@]}" #afficher le nombre de tests réussis
if [ ${#PASSED[@]} -eq 0 ]; then #si il y a pas de tests réussis
    echo " (None)" 
else 
    for test in "${PASSED[@]}"; do #pour chaque test réussi dans la liste des tests réussis
        echo " - $test" #afficher le nom du test réussi
    done

fi

echo ":x: Tests échoués : ${#FAILED[@]}" #afficher le nombre de tests échoués
if [ ${#FAILED[@]} -eq 0 ]; then #si il y a pas de tests échoués
    echo " (None)"
else
    for test in "${FAILED[@]}"; do #pour chaque test échoué dans la liste des tests échoués
        echo " - $test" #afficher le nom du test échoué
    done
fi

echo ":hourglass_flowing_sand: Tests timeoutés : ${#TIMEOUTED[@]}" #afficher le nombre de tests timeoutés
if [ ${#TIMEOUTED[@]} -eq 0 ]; then #si il y a pas de tests timeoutés
    echo " (None)"
else
    for test in "${TIMEOUTED[@]}"; do #pour chaque test timeouté dans la liste des tests timeoutés
        echo " - $test" #afficher le nom du test timeouté
    done
fi

Total=$(( ${#PASSED[@]} + ${#FAILED[@]} + ${#TIMEOUTED[@]} )) #calculer le nombre total de tests
TotalSucces =$(( ${#PASSED[@]} )) #calculer le nombre de tests réussis
TotalFailed =$(( ${#FAILED[@]} + ${#TIMEOUTED[@]} )) #calculer le nombre de tests échoués
echo "Total : $Total tests, $TotalSucces réussis." #afficher le nombre total de tests et le nombre de tests réussis

if [ $TotalFailed -gt 0 ]; then #si il y a des tests échoués
    exit 1 #sortir avec un code d'erreur pour indiquer que des tests ont échoué
else
    exit 0 #sortir avec un code de succès pour indiquer que tous les tests ont réussi
fi