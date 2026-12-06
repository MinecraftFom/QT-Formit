# Formit Developer Booklet

## Todo

* Add gui ([Detailed docs](dev/GUI.md))
* Add project management (set a project manager that contains all the project in the todo list and can directly create and launch ide for the user)

## Coding Standards

* Every single method should be named capitalized
* Every single constant / variable should be named capitalized
* Always add a __cplusplus check before every function declared in a header file
* Always add a copyright at the very beginning of the file (write your own name if the file is completely contributed by you, or you have to leave it with the name of the initial creator)
* Always add a few line of comments to mark the usages of the functions, variables and the parameters of a function, but only in standard English
* Never ever touch anything inside the cmake file, which holds the build files and the project settings
* If you are trying to add some cross-platform functionalities, remember to add the platform check using c macros
* Only use cplusplus when you are coding gui in QT, otherwise, use c
* Only do modification and file addition, file deletion is strictly banned. If you have to do so, contact Fom477
* All header files should be put under `includes`, while all the code files should be put under `src`

## Copyright

* We don't accept any kind of commercial modification
* We don't expect to see any kind of usage without names on it
* We would like to see all our contributors' names the projects using this project
* Nobody should delete any license or copyright written in code
