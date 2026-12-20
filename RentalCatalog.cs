namespace Rental;

// Обобщённый каталог арендуемых объектов
public sealed class RentalCatalog<T> where T : IRentable
{
    private readonly List<T> _items = new();

    public string Name { get; }
    public int Count => _items.Count;
    public IReadOnlyList<T> Items => _items;
    public T this[int index] => _items[index];

    public RentalCatalog(string name)
    {
        Name = name ?? throw new ArgumentNullException(nameof(name));
    }

    public void Add(T item)
    {
        ArgumentNullException.ThrowIfNull(item);
        _items.Add(item);
    }

    public int CountAvailable() => _items.Count(item => item.IsAvailableForRent);

    public List<T> ReleaseAll()
    {
        var released = new List<T>(_items);
        _items.Clear();
        return released;
    }

    // Обобщённый метод внутри обобщённого класса со своим параметром типа U
    public void TakeAllFrom<U>(RentalCatalog<U> source) where U : T
    {
        ArgumentNullException.ThrowIfNull(source);
        foreach (U item in source.ReleaseAll())
        {
            _items.Add(item);
        }
    }
}