import java.util.List;

// Interfaz generica para guardar y cargar listas de elementos.
public interface Storage<T> {
    void save(List<T> items) throws TaskException;

    List<T> load() throws TaskException;
}
