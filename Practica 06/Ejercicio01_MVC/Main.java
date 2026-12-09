public class Main {
    public static void main(String[] args) {
        TaskView view = new TaskView();

        // Inyeccion del almacenamiento SQLite en el modelo.
        Storage<Task> sqliteStorage = new SqliteTaskStorage("tareas.db");
        TaskModel model = new TaskModel(sqliteStorage);
        TaskController controller = new TaskController(model, view);

        controller.addTask("Estudiar el patron MVC");
        controller.addTask("Preparar la exposicion");
        controller.addTask("Revisar el informe");
        controller.addTask("Comprar materiales");
        System.out.println();
        controller.displayTasks();

        System.out.println();
        controller.completeTask(0);
        controller.updateTask(1, "Preparar las diapositivas");
        controller.deleteTask(3);
        controller.deleteTask(7);
        System.out.println();
        controller.displayTasks();

        System.out.println();
        controller.saveTasks();

        // Un modelo nuevo empieza vacio y recupera las tareas desde SQLite.
        System.out.println();
        TaskModel reloadedModel = new TaskModel(sqliteStorage);
        TaskController reloadedController = new TaskController(reloadedModel, view);
        reloadedController.displayTasks();
        reloadedController.loadTasks();
        reloadedController.displayTasks();

        // Prueba con almacenamiento en archivo de texto.
        System.out.println();
        System.out.println("Cambio de almacenamiento a archivo de texto:");
        Storage<Task> fileStorage = new FileTaskStorage("tareas.txt");
        TaskModel fileModel = new TaskModel(fileStorage);
        TaskController fileController = new TaskController(fileModel, view);
        fileController.addTask("Verificar separacion de capas");
        fileController.addTask("Probar cambio de almacenamiento");
        fileController.completeTask(0);
        fileController.saveTasks();

        TaskModel fileReloadedModel = new TaskModel(fileStorage);
        TaskController fileReloadedController = new TaskController(fileReloadedModel, view);
        fileReloadedController.loadTasks();
        fileReloadedController.displayTasks();
    }
}
