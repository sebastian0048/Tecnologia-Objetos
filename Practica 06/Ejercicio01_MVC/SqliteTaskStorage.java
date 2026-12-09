import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Statement;
import java.util.ArrayList;
import java.util.List;

// Implementacion de almacenamiento sobre SQLite mediante JDBC.
public class SqliteTaskStorage implements Storage<Task> {
    private final String jdbcUrl;

    public SqliteTaskStorage(String dbPath) {
        this.jdbcUrl = "jdbc:sqlite:" + dbPath;
    }

    private void ensureSchema(Connection conn) throws SQLException {
        String sql = "CREATE TABLE IF NOT EXISTS tasks ("
                + "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                + "name TEXT NOT NULL, "
                + "completed INTEGER NOT NULL"
                + ")";
        try (Statement stmt = conn.createStatement()) {
            stmt.execute(sql);
        }
    }

    @Override
    public void save(List<Task> items) throws TaskException {
        try (Connection conn = DriverManager.getConnection(jdbcUrl)) {
            ensureSchema(conn);
            conn.setAutoCommit(false);
            try (Statement clearStmt = conn.createStatement();
                 PreparedStatement insertStmt = conn.prepareStatement(
                         "INSERT INTO tasks (name, completed) VALUES (?, ?)")) {
                clearStmt.executeUpdate("DELETE FROM tasks");
                for (Task task : items) {
                    insertStmt.setString(1, task.getName());
                    insertStmt.setInt(2, task.isCompleted() ? 1 : 0);
                    insertStmt.executeUpdate();
                }
                conn.commit();
            } catch (SQLException e) {
                conn.rollback();
                throw e;
            }
        } catch (SQLException e) {
            throw new TaskException("no se pudo guardar en SQLite: " + e.getMessage());
        }
    }

    @Override
    public List<Task> load() throws TaskException {
        List<Task> items = new ArrayList<>();
        try (Connection conn = DriverManager.getConnection(jdbcUrl)) {
            ensureSchema(conn);
            try (Statement stmt = conn.createStatement();
                 ResultSet rs = stmt.executeQuery("SELECT name, completed FROM tasks ORDER BY id ASC")) {
                while (rs.next()) {
                    String name = rs.getString("name");
                    boolean completed = rs.getInt("completed") != 0;
                    items.add(new Task(name, completed));
                }
            }
        } catch (SQLException e) {
            throw new TaskException("no se pudo cargar desde SQLite: " + e.getMessage());
        }
        return items;
    }
}
